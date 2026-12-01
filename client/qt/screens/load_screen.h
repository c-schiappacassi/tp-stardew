#ifndef LOADSCREEN_H
#define LOADSCREEN_H

#include <QWidget>
#include <vector>

#include <string>
#include "dtos/game_dtos.h"
#include "qt/common/farmer_sprites.h"

class QLabel;
class QVBoxLayout;
class SpriteButton;

class LoadScreen : public QWidget {
    Q_OBJECT

public:
    explicit LoadScreen(QWidget* parent = nullptr);
    void setGames(const std::vector<GameInfoDTO>& games);

signals:
    void backRequested();
    void resumeRequested(const std::string& gameId);

private:
    SpriteButton* makeRow(const GameInfoDTO& gameInfo);
    void connectButtons(SpriteButton* upButton, SpriteButton* downButton, SpriteButton* backButton);
    void showRows();
    std::vector<GameInfoDTO> games;
    int firstRow = 0;
    QVBoxLayout* rowsLayout;
    QPixmap frames;
    FarmerSprites sprites;
};

#endif  // LOADSCREEN_H