#include "game_manager.h"

#include <exception>
#include <utility>

#include "loading/game_loader.h"
#include "sessions/game_sessions.h"

#include "game.h"
#include "server_constants.h"

GameManager::GameManager(const GameConfig& config):
        config(config), persistence(server_constants::SAVES), games(persistence.getGames()) {}

GameManager::~GameManager() { stopAll(); }

void GameManager::startGame(const std::string& id, const std::shared_ptr<Game>& game) {
    game->setSaveCallback([this](const PersistenceDTO& data) {
        std::lock_guard<std::mutex> lock(persistenceMtx);
        persistence.saveGame(data);
    });
    games.start(id, game);
}

GameSession GameManager::createGame(const CreateGameDTO& dto,
                                    const std::shared_ptr<OutQueue>& output) {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    try {
        const auto id = games.reserveGameId();
        auto prepared = GameLoader::prepare(dto.mapPath, dto.worldId, config.interiors);
        auto game =
                std::make_shared<Game>(id, dto.gameName, dto.worldId, std::move(prepared), config);
        auto session = game->createGame(dto, output);
        if (session.status.status != StatusCode::Ok)
            return session;
        {
            std::lock_guard<std::mutex> saveLock(persistenceMtx);
            persistence.createGame(game->getPersistenceData(), dto.mapPath);
        }
        startGame(id, game);
        return session;
    } catch (const std::exception& error) {
        return GameSessions::failure(std::string(server_constants::COULD_NOT_CREATE_GAME_PREFIX) +
                                     error.what());
    }
}

std::shared_ptr<Game> GameManager::loadSavedGame(const std::string& code) {
    PersistenceDTO saved;
    std::string mapPath;
    {
        std::lock_guard<std::mutex> saveLock(persistenceMtx);
        if (!persistence.gameExists(code))
            return nullptr;
        saved = persistence.loadGame(code);
        mapPath = persistence.mapPathFor(code);
    }
    auto prepared = GameLoader::prepare(mapPath, saved.mapId, config.interiors);
    auto game = std::make_shared<Game>(saved.id, saved.farmName, saved.mapId, std::move(prepared),
                                       config, ChatServices{}, saved.worldSeed);
    game->restorePersistenceData(saved);
    return game;
}

GameSession GameManager::joinGame(const JoinGameDTO& dto, const std::shared_ptr<OutQueue>& output) {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    try {
        auto game = games.find(dto.code);
        const bool active = game != nullptr;
        if (!active)
            game = loadSavedGame(dto.code);
        if (!game)
            return GameSessions::failure(server_constants::NO_GAME_EXISTS_WITH_THAT_CODE);
        auto session = game->joinGame(dto, output, [&](const PlayerDataLocal& initial) {
            std::lock_guard<std::mutex> saveLock(persistenceMtx);
            persistence.registerPlayer(dto.code, dto.userName, initial);
        });
        if (!active && session.status.status == StatusCode::Ok)
            startGame(dto.code, game);
        return session;
    } catch (const std::exception& error) {
        return GameSessions::failure(
                std::string(server_constants::ERROR_RESTORING_THE_GAME_PREFIX) + error.what());
    }
}

GameSession GameManager::resumeGame(const ResumeGameDTO& dto,
                                    const std::shared_ptr<OutQueue>& output) {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    try {
        if (const auto game = games.find(dto.gameId)) {
            return game->resumeGame(dto, output);
        }
        auto game = loadSavedGame(dto.gameId);
        if (!game)
            return GameSessions::failure(server_constants::COULD_NOT_RESTORE_THE_GAME);
        auto session = game->resumeGame(dto, output);
        if (session.status.status != StatusCode::Ok)
            return session;
        startGame(dto.gameId, game);
        return session;
    } catch (const std::exception& error) {
        return GameSessions::failure(
                std::string(server_constants::ERROR_RESTORING_THE_GAME_PREFIX) + error.what());
    }
}

bool GameManager::codeExists(const std::string& code) {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    std::lock_guard<std::mutex> saveLock(persistenceMtx);
    return games.find(code) != nullptr || persistence.gameExists(code);
}

std::vector<GameInfoDTO> GameManager::listGames(const std::string& userName) {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    std::lock_guard<std::mutex> saveLock(persistenceMtx);
    return persistence.listGamesFor(userName);
}

CommandSubmission GameManager::disconnectPlayer(const std::string& gameId, uint16_t playerId) {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    const auto game = games.find(gameId);
    if (!game) {
        return CommandSubmission::GameNotFound;
    }
    if (game->disconnectAndShouldStop(playerId)) {
        games.stop(gameId);
    }
    return CommandSubmission::Enqueued;
}

CommandSubmission GameManager::enqueueCommand(const std::string& gameId, uint16_t playerId,
                                              std::shared_ptr<CommandDTO> command) {
    if (command && command->type() == MessageType::ExitGame) {
        return disconnectPlayer(gameId, playerId);
    }
    const auto game = games.find(gameId);
    if (game) {
        return game->enqueueCommand(playerId, std::move(command));
    }
    return CommandSubmission::GameNotFound;
}

qtStatus GameManager::checkJoin(const CheckCodeDTO& dto) {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    qtStatus reply{};
    try {
        auto game = games.find(dto.code);
        if (!game)
            game = loadSavedGame(dto.code);
        if (game) {
            reply = game->checkJoin(dto);
        } else {
            reply.status = StatusCode::Error;
            reply.errorMsg = server_constants::NO_GAME_EXISTS_WITH_THAT_CODE;
        }
    } catch (const std::exception& error) {
        reply.status = StatusCode::Error;
        reply.errorMsg =
                std::string(server_constants::ERROR_RESTORING_THE_GAME_PREFIX) + error.what();
    }
    return reply;
}

void GameManager::stopAll() {
    std::lock_guard<std::mutex> lock(lifecycleMtx);
    games.stopAll();
}
