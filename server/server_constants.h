#pragma once

#include <cstdint>

namespace server_constants {
const int PLAYER_STEP = 4;
inline constexpr char GIVE_ITEMS_HEADER[] = "Available items for /cheat give:";
inline constexpr char ITEM_LIST_SEPARATOR[] = ", ";
inline constexpr char ACCEPTED_YOUR_GIFT_SEPARATOR[] = " accepted your gift: ";
inline constexpr char ACCEPT_ERROR_PREFIX[] = "Accept error: ";
inline constexpr char ACTION[] = "action";
inline constexpr char ADDED_PREFIX[] = "Added ";
inline constexpr char ADD_GOLD[] = "add_gold";
inline constexpr char ALL_YOUR_UNLOCKED_REWARDS_HAVE_BEEN_DELIVERED[] =
        "All your unlocked rewards have been delivered.";
inline constexpr char AMOUNT_SUFFIX[] = " amount (";
inline constexpr char ANIMALAVAILABLEPRODUCTS[] = "animalAvailableProducts";
inline constexpr char ANIMALPRODUCTIONPROGRESS[] = "animalProductionProgress";
inline constexpr char ANIMALS[] = "animals";
inline constexpr char ANIMALS_READY_TO_PRODUCE_PREFIX[] = "Animals ready to produce: ";
inline constexpr char ANIMAL_COLORS_BROWN_COW_WHITE_COW_BROWN_CHICKEN_WHITE_CHICKEN_BLUE_CHICKEN[] =
        "Animal colors: brown_cow, white_cow, brown_chicken, white_chicken, blue_chicken, "
        "void_chicken.";
inline constexpr char APPROACH_A_MERCHANT_AND_INTERACT_BEFORE_TRADING[] =
        "Approach a merchant and interact before trading.";
inline constexpr char APPROACH_THE_PLAYER_TO_ACCEPT_THE_GIFT[] =
        "Approach the player to accept the gift.";
inline constexpr char APPROACH_THE_PLAYER_TO_OFFER_A_GIFT[] =
        "Approach the player to offer a gift.";
inline constexpr char AT_SIGN[] = "@";
inline constexpr char A_CHARACTER_WITH_THAT_NAME_ALREADY_EXISTS_IN_THIS_GAME[] =
        "A character with that name already exists in this game";
inline constexpr char A_CONNECTED_PLAYER_NEEDS_AN_OUTPUT[] = "A connected player needs an output";
inline constexpr char A_PLAYABLE_FARM_MUST_CONTAIN_BETWEEN_1_AND_4_HOUSES[] =
        "A playable farm must contain between 1 and 4 houses";
inline constexpr char A_PLAYER_WITH_THAT_NAME_ALREADY_EXISTS[] =
        "A player with that name already exists";
inline constexpr char B[] = "b";
inline constexpr char BACKGROUND[] = "background";
inline constexpr char BASE[] = "base";
inline constexpr char BASE_OUTSIDE_POSITION_RANGE[] = "Base outside Position range";
inline constexpr char BASE_SUFFIX[] = " (base)";
inline constexpr char BEDS[] = "beds";
inline constexpr char BEIGE_RUG[] = "beige_rug";
inline constexpr char BLUE_ARM_COUCH[] = "blue_arm_couch";
inline constexpr char BLUE_CHICKEN[] = "blue_chicken";
inline constexpr char BLUE_JUNIMO_PUSHEE[] = "blue_junimo_pushee";
inline constexpr char BLUE_RUG[] = "blue_rug";
inline constexpr char BONSAI[] = "bonsai";
inline constexpr char BOOK_SHELF[] = "book_shelf";
inline constexpr char BOTH_PLAYERS_MUST_BE_ABLE_TO_ACT_TO_EXCHANGE_GIFTS[] =
        "Both players must be able to act to exchange gifts.";
inline constexpr char BROWN_ARM_COUCH[] = "brown_arm_couch";
inline constexpr char BROWN_CHICKEN[] = "brown_chicken";
inline constexpr char BROWN_COW[] = "brown_cow";
inline constexpr char BROWN_SOFA[] = "brown_sofa";
inline constexpr char BUILDINGS[] = "buildings";
inline constexpr char BUNDLES_UPDATED_REWARDS_ARE_GRANTED_ONLY_ONCE_PER_PLAYER[] =
        "Bundles updated. Rewards are granted only once per player.";
inline constexpr char BUNDLE_NAMES_CROPS_METALS_ANIMALS_COMBAT_MONEY_COMPLETING_ALL_ENDS_THE_GAME
        [] = "Bundle names: crops, metals, animals, combat, money. Completing all ends the game.";
inline constexpr char BUNDLE_PREFIX[] = "Bundle ";
inline constexpr char BUYING_PREFIX[] = "Buying ";
inline constexpr char BUYING_PRICES_ARE_FOR_BASE_QUALITY_ITEM_QUALITY_GOOD_X1_25_EXCELLENT[] =
        "Buying prices are for base quality. Item quality: good x1.25, excellent x2, incredible "
        "x4, perfect x"
        "8.";
inline constexpr char CANCELLED_THE_GIFT_OFFER_SUFFIX[] = " cancelled the gift offer.";
inline constexpr char CANNOT_ADD_ANIMALS_CHECK_THE_AMOUNT_FARM_SPACE_AND_SPECIES_LIMIT_NO[] =
        "Cannot add animals: check the amount, farm space and species limit. No animals were "
        "added.";
inline constexpr char CANNOT_CLOSE_TOML_FILE_PREFIX[] = "Cannot close TOML file: ";
inline constexpr char CANNOT_OPEN_FILE_FOR_WRITING_PREFIX[] = "Cannot open file for writing: ";
inline constexpr char CANNOT_PARSE_TOML_FILE[] = "Cannot parse TOML file '";
inline constexpr char CANNOT_RESTORE_GAME_WITH_MISMATCHED_IDENTITY_OR_STATE[] =
        "Cannot restore game with mismatched identity or state";
inline constexpr char CANNOT_RESTORE_PLAYER_ROSTER[] = "Cannot restore player roster";
inline constexpr char CANNOT_SAVE_UNREGISTERED_GAME_PREFIX[] = "Cannot save unregistered game: ";
inline constexpr char CANNOT_SPAWN_ENEMIES_CHECK_YOUR_STATE_FREE_SPACE_AND_THE_ROOM_S[] =
        "Cannot spawn enemies: check your state, free space and the room's enemy limit. No enemies "
        "were added"
        ".";
inline constexpr char CANNOT_TELEPORT_THE_DESTINATION_IS_UNAVAILABLE_OR_YOU_CANNOT_ACT_TRY_CHEAT[] =
        "Cannot teleport: the destination is unavailable or you cannot act. Try /cheat heal.";
inline constexpr char CANNOT_WRITE_TOML_FILE_PREFIX[] = "Cannot write TOML file: ";
inline constexpr char CAPACITY_AND_LIMIT_MUST_BE_GREATER_THAN_ZERO[] =
        "Capacity and limit must be greater than zero";
inline constexpr char CARE_ANIMALS[] = "care_animals";
inline constexpr char CARE_CROPS[] = "care_crops";
inline constexpr char CATALOG_UNIT_PRICES_IN_GOLD[] = "Catalog (unit prices in gold):";
inline constexpr char CAT_FIRE_PLACE[] = "cat_fire_place";
inline constexpr char CELL_OUTSIDE_POSITION_RANGE[] = "Cell outside Position range";
inline constexpr char CELL_SIZE_MUST_BE_POSITIVE[] = "Cell size must be positive";
inline constexpr char CENTER[] = "center";
inline constexpr char CHAIR[] = "chair";
inline constexpr char CHARACTERNAME[] = "characterName";
inline constexpr char CHAT_MESSAGES[] = "chat messages";
inline constexpr char CHEATS[] = "Cheats";
inline constexpr char CHEATS_ARE_NOT_AVAILABLE_YET[] = "Cheats are not available yet.";
inline constexpr char CHEATS_CANNOT_CHANGE_THE_GAME_AFTER_THE_DAY_OR_GAME_HAS_ENDED[] =
        "Cheats cannot change the game after the day or game has ended.";
inline constexpr char CHEST[] = "chest";
inline constexpr char CHESTINVENTORIES[] = "chestInventories";
inline constexpr char CHICKEN[] = "chicken";
inline constexpr char CHOOSE_AN_INVENTORY_SLOT_CONTAINING_THE_ITEM_TO_DONATE[] =
        "Choose an inventory slot containing the item to donate.";
inline constexpr char CLEARED_SLOT_PREFIX[] = "Cleared slot ";
inline constexpr char CLEAR_SLOT[] = "clear_slot";
inline constexpr char CLINT[] = "Clint";
inline constexpr char CLINT_2[] = "clint";
inline constexpr char CLOCK_FIRE_PLACE[] = "clock_fire_place";
inline constexpr char CLOSE_BRACKET[] = "]";
inline constexpr char COAL_2[] = "coal";
inline constexpr char COINS[] = "coins";
inline constexpr char COINS_PER_PLAYER_SUFFIX[] = " coins per player.";
inline constexpr char COINS_PREFIX[] = "Coins: ";
inline constexpr char COLLISION_CENTER_OUT_OF_RANGE[] = "Collision center out of range";
inline constexpr char COLON_SPACE[] = ": ";
inline constexpr char COMBAT[] = "combat";
inline constexpr char COMBATPROGRESS[] = "combatProgress";
inline constexpr char COMMANDS_CATALOG_BUY_PRODUCT_AMOUNT_SELL_PRODUCT_AMOUNT[] =
        "Commands: /catalog | /buy product amount | /sell product amount";
inline constexpr char COMMAND_ACCEPT[] = "/accept";
inline constexpr char COMMAND_BUY[] = "/buy";
inline constexpr char COMMAND_CANCEL_GIFT[] = "/cancel_gift";
inline constexpr char COMMAND_CATALOG[] = "/catalog";
inline constexpr char COMMAND_CENTER[] = "/center";
inline constexpr char COMMAND_CHEAT[] = "/cheat";
inline constexpr char COMMAND_CHEATS[] = "/cheats";
inline constexpr char COMMAND_CHEAT_ADD_GOLD_N_CHEAT_REMOVE_GOLD_N_1_TO_4294967295[] =
        "/cheat add_gold N | /cheat remove_gold N (1 to 4294967295)";
inline constexpr char COMMAND_CHEAT_CLEAR_SLOT_N_SLOTS_START_AT_1_CHEAT_SPAWN_ANIMAL_COW[] =
        "/cheat clear_slot N (slots start at 1) | /cheat spawn_animal cow|chicken N";
inline constexpr char COMMAND_CHEAT_COMPLETE_BUNDLE_IDENTIFIER_CHEAT_COMPLETE_BUNDLES[] =
        "/cheat complete_bundle identifier | /cheat complete_bundles";
inline constexpr char COMMAND_CHEAT_GIVE_PRODUCT_N_NONE_BASE_GOOD_EXCELLENT_INCREDIBLE_PERFECT[] =
        "/cheat give product N [none|base|good|excellent|incredible|perfect]";
inline constexpr char COMMAND_CHEAT_ITEMS_HELP[] = "/cheat items (list items for /cheat give)";
inline constexpr char COMMAND_CHEAT_HEALTH_N_CHEAT_ENERGY_N_0_TO_65535[] =
        "/cheat health N | /cheat energy N (0 to 65535)";
inline constexpr char COMMAND_CHEAT_HEAL_CHEAT_END_DAY_AFFECTS_ALL_PLAYERS[] =
        "/cheat heal | /cheat end_day (affects all players)";
inline constexpr char COMMAND_CHEAT_KILL_ENEMY_NEAREST_CHEAT_KILL_ENEMIES_CURRENT_MINE_FLOOR[] =
        "/cheat kill_enemy (nearest) | /cheat kill_enemies (current mine floor)";
inline constexpr char COMMAND_CHEAT_NEXT_LEVEL_CHEAT_CARE_CROPS_CHEAT_CARE_ANIMALS[] =
        "/cheat next_level | /cheat care_crops | /cheat care_animals";
inline constexpr char
        COMMAND_CHEAT_SPAWN_ENEMY_SKELETON_ORC_VAMPIRE_MALE_VAMPIRE_FEMALE_VAMPIRE_PAIR_SKULL[] =
                "/cheat spawn_enemy skeleton|orc|vampire_male|vampire_female|vampire_pair|skull "
                "[N]";
inline constexpr char
        COMMAND_CHEAT_WARP_FARM_TOWN_HOME_CENTER_PIERRE_MARNIE_ROBIN_CLINT_MINE_LEVEL[] =
                "/cheat warp farm|town|home|center|pierre|marnie|robin|clint|mine [level]";
inline constexpr char COMMAND_DONATE[] = "/donate";
inline constexpr char COMMAND_DONATE_COINS[] = "/donate_coins";
inline constexpr char COMMAND_DONATE_PRODUCT_AMOUNT_DONATE_COINS_AMOUNT_REWARDS[] =
        "/donate product amount | /donate_coins amount | /rewards";
inline constexpr char COMMAND_GIFT[] = "/gift";
inline constexpr char COMMAND_PLAYERS[] = "/players";
inline constexpr char COMMAND_REJECT[] = "/reject";
inline constexpr char COMMAND_REWARDS[] = "/rewards";
inline constexpr char COMMAND_SELL[] = "/sell";
inline constexpr char COMMUNITYCENTERACTIONPROGRESS[] = "communityCenterActionProgress";
inline constexpr char COMMUNITY_CENTER[] = "Community Center";
inline constexpr char COMMUNITY_CENTER_SHARED_PROGRESS_FOR_THIS_GAME[] =
        "Community center: shared progress for this game.";
inline constexpr char COMMUNITY_REWARD_ACTIVE_TODAY_BUY_AT_HALF_PRICE_AND_SELL_FOR_DOUBLE[] =
        "Community reward active today: buy at half price and sell for double.";
inline constexpr char COMPLETED[] = ": COMPLETED";
inline constexpr char COMPLETED_2[] = "completed";
inline constexpr char COMPLETED_YOUR_REWARD_IS_UNLOCKED_SUFFIX[] =
        " completed. Your reward is unlocked.";
inline constexpr char COMPLETE_BUNDLE[] = "complete_bundle";
inline constexpr char COMPLETE_BUNDLES[] = "complete_bundles";
inline constexpr char
        CONGRATULATIONS_ALL_COMMUNITY_CENTER_BUNDLES_ARE_COMPLETE_YOU_FINISHED_THE_GAME[] =
                "Congratulations! All community center bundles are complete. You finished the "
                "game.";
inline constexpr char CONNECTED_PLAYERS[] = "Connected players:";
inline constexpr char COULD_NOT_COMPLETE_THE_SALE[] = "Could not complete the sale.";
inline constexpr char COULD_NOT_CREATE_GAME_PREFIX[] = "Could not create game: ";
inline constexpr char COULD_NOT_EXECUTE_THE_COMMAND_TRY_AGAIN[] =
        "Could not execute the command. Try again.";
inline constexpr char COULD_NOT_LOAD_THE_GAME_DUNGEON[] = "Could not load the game dungeon";
inline constexpr char COULD_NOT_LOAD_THE_GAME_FARM[] = "Could not load the game farm";
inline constexpr char COULD_NOT_REGISTER_THE_PLAYER[] = "Could not register the player";
inline constexpr char COULD_NOT_RESTORE_THE_GAME[] = "Could not restore the game";
inline constexpr char COULD_NOT_START_THE_CONVERSATION_TRY_AGAIN[] =
        "Could not start the conversation. Try again.";
inline constexpr char COW[] = "cow";
inline constexpr char CROPGROWTHPROGRESS[] = "cropGrowthProgress";
inline constexpr char CROPS[] = "crops";
inline constexpr char CROPS_READY_TO_HARVEST_PREFIX[] = "Crops ready to harvest: ";
inline constexpr char CROPWATERREMAININGTIME[] = "cropWaterRemainingTime";
inline constexpr char CROP_TIMES_MUST_BE_POSITIVE[] = "Crop times must be positive";
inline constexpr char WORLD_SEED[] = "worldSeed";
inline constexpr char CURRENTDAY[] = "currentDay";
inline constexpr char CURRENTLEVEL[] = "currentLevel";
inline constexpr char CURRENTLEVELDATA[] = "currentLevelData";
inline constexpr char CURRENTSLOT[] = "currentSlot";
inline constexpr char CURRENTZONE[] = "currentZone";
inline constexpr char CUSTOM[] = "custom";
inline constexpr char DATA[] = "data";
inline constexpr char DAY_DURATION_DOES_NOT_ALLOW_DEFINING_FARM_CYCLES[] =
        "Day duration does not allow defining farm cycles";
inline constexpr char DAY_DURATION_MUST_BE_POSITIVE[] = "Day duration must be positive";
inline constexpr char DECOR[] = "decor";
inline constexpr char DETAILS_CENTER_CROPS_METALS_ANIMALS_COMBAT_MONEY[] =
        "Details: /center crops|metals|animals|combat|money";
inline constexpr char DIR[] = "dir";
inline constexpr char DISCONNECTED_MINE_PASSAGES_IN_PREFIX[] = "Disconnected mine passages in ";
inline constexpr char DISCOUNT[] = "discount";
inline constexpr char DOT[] = ".";
inline constexpr char DUNGEON[] = "dungeon";
inline constexpr char DUNGEONLEVEL[] = "dungeonLevel";
inline constexpr char DUPLICATE_ANIMAL_DEFINITION_OR_ZERO_DURATION_OR_LIMIT[] =
        "Duplicate animal definition or zero duration or limit";
inline constexpr char DUPLICATE_CHARACTER_NAME_IN_SAVE[] = "Duplicate character name in save";
inline constexpr char DUPLICATE_CHEST_INVENTORY[] = "Duplicate chest inventory";
inline constexpr char DUPLICATE_CHEST_OR_MISSING_CONTENTS[] = "Duplicate chest or missing contents";
inline constexpr char DUPLICATE_CROP_DEFINITION_OR_ZERO_DURATION[] =
        "Duplicate crop definition or zero duration";
inline constexpr char DUPLICATE_FURNITURE_IDENTIFIER[] = "Duplicate furniture identifier";
inline constexpr char DUPLICATE_GAME_ID_IN_PERSISTENCE_INDEX_PREFIX[] =
        "Duplicate game ID in persistence index: ";
inline constexpr char DUPLICATE_INTERIOR_TEMPLATE[] = "duplicate interior template";
inline constexpr char DUPLICATE_TOWN_INTERIOR_IN_TOML[] = "Duplicate town interior in TOML";
inline constexpr char EGG[] = "egg";
inline constexpr char ELAPSED[] = "elapsed";
inline constexpr char EMPTY[] = "";
inline constexpr char EMPTYSOILELAPSED[] = "emptySoilElapsed";
inline constexpr char EMPTY_COMMAND[] = "Empty command";
inline constexpr char EMPTY_NUMERIC_TOML_KEY[] = "Empty numeric TOML key";
inline constexpr char EMPTY_USERNAME_IN_SAVE[] = "Empty username in save";
inline constexpr char END_DAY[] = "end_day";
inline constexpr char ENEMIES[] = "enemies";
inline constexpr char ENEMIES_ON_THIS_FLOOR_SUFFIX[] = " enemies on this floor.";
inline constexpr char ENERGY[] = "Energy";
inline constexpr char ENERGY_2[] = "energy";
inline constexpr char ENTER_THE_COMMUNITY_CENTER_TO_DONATE_CHECK_CENTER_FROM_ANYWHERE[] =
        "Enter the community center to donate. Check /center from anywhere.";
inline constexpr char ENTER_THE_MINE_FIRST_CHEAT_WARP_MINE_1[] =
        "Enter the mine first: /cheat warp mine 1.";
inline constexpr char ENTITYID_MUST_BE_NONZERO[] = "EntityId must be nonzero";
inline constexpr char ENTRY[] = "entry";
inline constexpr char ERROR_IN_GAME_PREFIX[] = "Error in Game: ";
inline constexpr char ERROR_JOINING_CLIENTHANDLER_PREFIX[] = "Error joining ClientHandler: ";
inline constexpr char ERROR_JOINING_CLIENT_DURING_REAP_PREFIX[] =
        "Error joining client during reap: ";
inline constexpr char ERROR_RESTORING_THE_GAME_PREFIX[] = "Error restoring the game: ";
inline constexpr char ERROR_SAVING_GAME_PREFIX[] = "Error saving game ";
inline constexpr char ERROR_SENDING_CLIENT_STATUS_PREFIX[] = "Error sending client status: ";
inline constexpr char ERROR_STOPPING_CLIENTHANDLER_PREFIX[] = "Error stopping ClientHandler: ";
inline constexpr char EVERY_FLOOR_TILE_MUST_BE_CONFIGURED_ONCE[] =
        "every floor tile must be configured once";
inline constexpr char EXCELLENT[] = "excellent";
inline constexpr char EXCELLENT_SUFFIX[] = " (excellent)";
inline constexpr char EXIT[] = "exit";
inline constexpr char EXPECTED_AN_ARRAY[] = "expected an array";
inline constexpr char EXPECTED_AN_INTEGER[] = "expected an integer";
inline constexpr char EXPECTED_A_STRING_IN_TOML_ARRAY[] = "Expected a string in TOML array";
inline constexpr char EXPECTED_A_TABLE[] = "expected a table";
inline constexpr char FAILED_TO_RESTORE_ANIMAL[] = "Failed to restore animal";
inline constexpr char FAILED_TO_RESTORE_CHEST[] = "Failed to restore chest";
inline constexpr char FAILED_TO_RESTORE_CROP[] = "Failed to restore crop";
inline constexpr char FAILED_TO_RESTORE_DECORATION[] = "Failed to restore decoration";
inline constexpr char FAILED_TO_RESTORE_TILLED_SOIL[] = "Failed to restore tilled soil";
inline constexpr char FARM[] = "farm";
inline constexpr char FARMNAME[] = "farmName";
inline constexpr char FARM_BUILDINGS_PREFIX[] = "farm.buildings[";
inline constexpr char FARM_DOOR_MINES[] = "farm.door_mines";
inline constexpr char FARM_DOOR_TOWN[] = "farm.door_town";
inline constexpr char FARM_HEIGHT[] = "farm.height";
inline constexpr char FARM_NOT_INITIALIZED[] = "Farm not initialized";
inline constexpr char FARM_PLAYER_HOUSES_DOES_NOT_MATCH_FARM_BUILDINGS[] =
        "farm.player_houses does not match farm.buildings";
inline constexpr char FARM_TOWN_RETURN[] = "farm.town_return";
inline constexpr char FARM_WIDTH[] = "farm.width";
inline constexpr char FIELD_BACKGROUND[] = ".background";
inline constexpr char FIELD_BACKGROUND_TEXTURE_ID[] = ".background.texture_id";
inline constexpr char FIELD_BACKGROUND_X[] = ".background.x";
inline constexpr char FIELD_BACKGROUND_Y[] = ".background.y";
inline constexpr char FIELD_BEDS[] = ".beds";
inline constexpr char FIELD_COLLECT_MILK_FROM_COWS_AND_EGGS_FROM_THE_GROUND[] =
        ". Collect milk from cows and eggs from the ground.";
inline constexpr char FIELD_DOOR[] = ".door";
inline constexpr char FIELD_DOOR_EXIT[] = ".door_exit";
inline constexpr char FIELD_DOOR_NEXT_LEVEL[] = ".door_next_level";
inline constexpr char FIELD_DOOR_PREFIX[] = ".door[";
inline constexpr char FIELD_ENTRY[] = ".entry";
inline constexpr char FIELD_EXIT[] = ".exit";
inline constexpr char FIELD_FURNITURE[] = ".furniture";
inline constexpr char FIELD_FURNITURE_DIRECTION[] = ".furniture.direction";
inline constexpr char FIELD_FURNITURE_ID[] = ".furniture.id";
inline constexpr char FIELD_HEIGHT[] = ".height";
inline constexpr char FIELD_MAKE_ROOM_IN_YOUR_INVENTORY[] = ". Make room in your inventory.";
inline constexpr char FIELD_MAKE_ROOM_IN_YOUR_WALLET[] = ". Make room in your wallet.";
inline constexpr char FIELD_NPC[] = ".npc";
inline constexpr char FIELD_PROGRESS_PREFIX[] = ". Progress: ";
inline constexpr char FIELD_RETURN[] = ".return";
inline constexpr char FIELD_TMP[] = ".tmp";
inline constexpr char FIELD_TOML[] = ".toml";
inline constexpr char FIELD_USE_ACCEPT_PREFIX[] = ". Use /accept ";
inline constexpr char FIELD_USE_CATALOG_TO_SEE_MY_PRODUCTS_AND_PRICES[] =
        ". Use /catalog to see my products and prices.";
inline constexpr char FIELD_WAITING_FOR_A_RESPONSE[] = ". Waiting for a response.";
inline constexpr char FIELD_WIDTH[] = ".width";
inline constexpr char FOR_SEPARATOR[] = " for ";
inline constexpr char FRAME_PIECES[] = "frame pieces";
inline constexpr char FRENZIED[] = "frenzied";
inline constexpr char FROM_SEPARATOR[] = " from ";
inline constexpr char FURNITURE[] = "furniture";
inline constexpr char FURNITURE_IN_TILES[] = "furnitureInTiles";
inline constexpr char G[] = "g";
inline constexpr char GAME[] = "game-";
inline constexpr char GAMES[] = "games";
inline constexpr char GAME_ALREADY_EXISTS_PREFIX[] = "Game already exists: ";
inline constexpr char GAME_CREATED[] = "Game created";
inline constexpr char GAME_ENTITY_IDENTIFIERS_EXHAUSTED[] = "Game entity identifiers exhausted";
inline constexpr char GAME_FILE_NOT_FOUND_PREFIX[] = "Game file not found: ";
inline constexpr char GAME_ID_CANNOT_BE_EMPTY[] = "Game ID cannot be empty";
inline constexpr char GAME_ID_DOES_NOT_MATCH_FILENAME_PREFIX[] =
        "Game ID does not match filename: ";
inline constexpr char GAME_IS_NOT_REGISTERED_PREFIX[] = "Game is not registered: ";
inline constexpr char GAME_MAP_PATH_IS_REQUIRED[] = "Game map path is required";
inline constexpr char GAME_RESUMED[] = "Game resumed";
inline constexpr char GIFT_OFFERED_TO_PREFIX[] = "Gift offered to ";
inline constexpr char GIVE[] = "give";
inline constexpr char GOLD_2[] = "gold";
inline constexpr char GOLD_HIGH[] = "gold_high";
inline constexpr char GOLD_IS_THE_MINERAL_DONATE_CURRENCY_WITH_DONATE_COINS[] =
        "gold is the mineral; donate currency with /donate_coins.";
inline constexpr char GOLD_LOW[] = "gold_low";
inline constexpr char GOLD_SUFFIX[] = " gold.";
inline constexpr char GOLD_TOTAL_SEPARATOR[] = " gold. Total: ";
inline constexpr char GOOD[] = "good";
inline constexpr char GOOD_SUFFIX[] = " (good)";
inline constexpr char GRANTED[] = "granted";
inline constexpr char GREEN_JUNIMO_PUSHEE[] = "green_junimo_pushee";
inline constexpr char GREEN_STOOL[] = "green_stool";
inline constexpr char GROUND_ITEMS[] = "ground items";
inline constexpr char HAIRCOLOR[] = "hairColor";
inline constexpr char HAIRMODEL[] = "hairModel";
inline constexpr char HARVESTEDCROPS[] = "harvestedCrops";
inline constexpr char HEAL[] = "heal";
inline constexpr char HEALTH[] = "Health";
inline constexpr char HEALTH_2[] = "health";
inline constexpr char HEALTH_AND_ENERGY_RESTORED_YOU_CAN_ACT_AGAIN[] =
        "Health and energy restored. You can act again.";
inline constexpr char HEIGHT[] = "height";
inline constexpr char HELDITEM[] = "heldItem";
inline constexpr char HELLO_PREFIX[] = "Hello, ";
inline constexpr char HOME[] = "home";
inline constexpr char HOUSEINDEX[] = "houseIndex";
inline constexpr char HOUSES[] = "houses";
inline constexpr char ID[] = "id";
inline constexpr char INCONSISTENT_SAVED_BUNDLES[] = "Inconsistent saved bundles";
inline constexpr char INCREDIBLE[] = "incredible";
inline constexpr char INCREDIBLE_OR_PERFECT_QUALITY_ONLY_REWARD_PREFIX[] =
        "Incredible or perfect quality only. Reward: ";
inline constexpr char INCREDIBLE_SUFFIX[] = " (incredible)";
inline constexpr char INDEX[] = "index";
inline constexpr char INDEX_TOML[] = "index.toml";
inline constexpr char INSIDE_THE_CENTER_DONATE_PRODUCT_AMOUNT_DONATE_COINS_AMOUNT[] =
        "Inside the center: /donate product amount | /donate_coins amount";
inline constexpr char INTEGER_OUT_OF_RANGE[] = "integer out of range";
inline constexpr char INTERIOR[] = "interior";
inline constexpr char INTERIORID[] = "interiorId";
inline constexpr char INTERIORS[] = "interiors";
inline constexpr char INTERIORS_INTERIOR_ID[] = "interiors.interior_id";
inline constexpr char INTERIORS_TOML_PATH[] = "server/config/interiors.toml";
inline constexpr char INTERIORS_TOML_NOT_FOUND_PREFIX[] = "Interiors TOML not found: ";
inline constexpr char INTERIOR_FURNITURE[] = "interior furniture";
inline constexpr char INTERIOR_ID[] = "interior_id";
inline constexpr char INVALID_ANIMAL_ENTRY[] = "Invalid animal entry";
inline constexpr char INVALID_ANIMAL_IDENTIFIER_OR_TIME[] = "Invalid animal identifier or time";
inline constexpr char INVALID_ANIMAL_POSITION[] = "Invalid animal position";
inline constexpr char INVALID_CHAT_MESSAGE[] = "Invalid chat message";
inline constexpr char INVALID_CHEST_ENTRY[] = "Invalid chest entry";
inline constexpr char INVALID_CHEST_IDENTIFIER_OR_POSITION[] =
        "Invalid chest identifier or position";
inline constexpr char INVALID_CHEST_INVENTORY[] = "Invalid chest inventory";
inline constexpr char INVALID_CHEST_INVENTORY_SLOT[] = "Invalid chest inventory slot";
inline constexpr char INVALID_CHEST_SLOT[] = "Invalid chest slot";
inline constexpr char INVALID_COIN_DONATION[] = "Invalid coin donation";
inline constexpr char INVALID_COLLISION_BOUNDS[] = "Invalid collision bounds";
inline constexpr char INVALID_COMBAT_CONFIGURATION[] = "Invalid combat configuration";
inline constexpr char INVALID_COMBAT_LOOT_ENTRY[] = "Invalid combat loot entry";
inline constexpr char INVALID_COMMUNITY_CENTER_ACTION[] = "Invalid community center action";
inline constexpr char INVALID_COMMUNITY_CENTER_CONFIGURATION[] =
        "Invalid community center configuration";
inline constexpr char INVALID_COMMUNITY_CENTER_REQUIREMENT[] =
        "Invalid community center requirement";
inline constexpr char INVALID_COMMUNITY_CENTER_TASK[] = "Invalid community center task";
inline constexpr char INVALID_CROP_ENTRY[] = "Invalid crop entry";
inline constexpr char INVALID_CROP_IDENTIFIER_POSITION_OR_TIMES[] =
        "Invalid crop identifier, position or times";
inline constexpr char INVALID_DECORATION_IDENTIFIER_POSITION_OR_ITEM[] =
        "Invalid decoration identifier, position or item";
inline constexpr char INVALID_DIMENSIONS_FOR_PREFIX[] = "Invalid dimensions for ";
inline constexpr char INVALID_DIRECTION[] = "invalid direction";
inline constexpr char INVALID_DONATION_KIND[] = "Invalid donation kind";
inline constexpr char INVALID_EMPTY_SOIL_PROGRESS_ENTRY[] = "Invalid empty soil progress entry";
inline constexpr char INVALID_ENEMY[] = "Invalid enemy";
inline constexpr char INVALID_ENEMY_DEFINITION[] = "Invalid enemy definition";
inline constexpr char INVALID_ENEMY_ENTRY[] = "Invalid enemy entry";
inline constexpr char INVALID_FARM_TEXTURE_ID[] = "Invalid farm texture ID";
inline constexpr char INVALID_FURNITURE[] = "Invalid furniture";
inline constexpr char INVALID_FURNITURE_ENTRY[] = "Invalid furniture entry";
inline constexpr char INVALID_GAME_ID_PREFIX[] = "Invalid game ID: ";
inline constexpr char INVALID_GRANTED_REWARD[] = "Invalid granted reward";
inline constexpr char INVALID_GROUND_ITEM[] = "Invalid ground item";
inline constexpr char INVALID_INDEX_TOML_EACH_GAME_MUST_BE_A_TABLE[] =
        "Invalid index.toml: each game must be a table";
inline constexpr char INVALID_INDEX_TOML_GAMES_MUST_BE_AN_ARRAY[] =
        "Invalid index.toml: 'games' must be an array";
inline constexpr char INVALID_INTERIOR_DIMENSIONS[] = "invalid interior dimensions";
inline constexpr char INVALID_INTERIOR_FURNITURE_ENTRY[] = "Invalid interior furniture entry";
inline constexpr char INVALID_INTERIOR_FURNITURE_POSITION[] = "Invalid interior furniture position";
inline constexpr char INVALID_INTERIOR_LOOT[] = "Invalid interior loot";
inline constexpr char INVALID_INTERIOR_PASSAGES_BEDS_OR_MERCHANT_POSITION[] =
        "invalid interior passages, beds or merchant position";
inline constexpr char INVALID_INVENTORY_STACK[] = "Invalid inventory stack";
inline constexpr char INVALID_ITEM_DONATION[] = "Invalid item donation";
inline constexpr char INVALID_LAST_MINE_TEMPLATE_PREFIX[] = "Invalid last mine template: ";
inline constexpr char INVALID_LOOT_ENTRY[] = "Invalid loot entry";
inline constexpr char INVALID_MAP_PATH_PREFIX[] = "Invalid map path: ";
inline constexpr char INVALID_MAP_PREFIX[] = "Invalid map: ";
inline constexpr char INVALID_MINERAL_ENTRY[] = "Invalid mineral entry";
inline constexpr char INVALID_MOVEMENT_STEP_OR_INTERVAL[] = "Invalid movement step or interval";
inline constexpr char INVALID_NUMERIC_TOML_KEY_PREFIX[] = "Invalid numeric TOML key: ";
inline constexpr char INVALID_OPEN_CHEST[] = "Invalid open chest";
inline constexpr char INVALID_OR_BLOCKED_POSITION_PREFIX[] = "Invalid or blocked position: ";
inline constexpr char INVALID_OR_DUPLICATE_FLOOR_TILE[] = "invalid or duplicate floor tile";
inline constexpr char INVALID_OR_DUPLICATE_FLOOR_TILE_IN_PREFIX[] =
        "Invalid or duplicate floor tile in ";
inline constexpr char INVALID_OR_DUPLICATE_FURNITURE[] = "Invalid or duplicate furniture";
inline constexpr char INVALID_OR_DUPLICATE_SAVED_HOUSE[] = "Invalid or duplicate saved house";
inline constexpr char INVALID_PENDING_COINS[] = "Invalid pending coins";
inline constexpr char INVALID_PENDING_SEEDS[] = "Invalid pending seeds";
inline constexpr char INVALID_PLAYER_CONFIGURATION[] = "Invalid player configuration";
inline constexpr char INVALID_PLAYER_ENTRY[] = "Invalid player entry";
inline constexpr char INVALID_PLAYER_PREVIEW_IN_PERSISTENCE_INDEX[] =
        "Invalid player preview in persistence index";
inline constexpr char INVALID_PROJECTILE_ENTRY[] = "Invalid projectile entry";
inline constexpr char INVALID_ROBIN_CATALOG[] = "Invalid Robin catalog";
inline constexpr char INVALID_SAVED_ANIMAL_PROGRESS[] = "Invalid saved animal progress";
inline constexpr char INVALID_SAVED_CHEST_FURNITURE_OR_CONTENTS[] =
        "Invalid saved chest furniture or contents";
inline constexpr char INVALID_SAVED_COMMUNITY_FLAG[] = "Invalid saved community flag";
inline constexpr char INVALID_SAVED_COMMUNITY_PROGRESS[] = "Invalid saved community progress";
inline constexpr char INVALID_SAVED_CROP_PROGRESS[] = "Invalid saved crop progress";
inline constexpr char INVALID_SAVED_DONATION[] = "Invalid saved donation";
inline constexpr char INVALID_SAVED_EMPTY_SOIL_TIME[] = "Invalid saved empty soil time";
inline constexpr char INVALID_SAVED_GROUND_ITEM[] = "Invalid saved ground item";
inline constexpr char INVALID_SAVED_HOUSE_DECORATION[] = "Invalid saved house decoration";
inline constexpr char INVALID_SAVED_HOUSE_STORAGE[] = "Invalid saved house storage";
inline constexpr char INVALID_SAVED_INTERIOR[] = "Invalid saved interior";
inline constexpr char INVALID_SAVED_INVENTORY_SLOT[] = "Invalid saved inventory slot";
inline constexpr char INVALID_SAVED_MARKET_DISCOUNT[] = "Invalid saved market discount";
inline constexpr char INVALID_SAVED_PLAYER_STATS[] = "Invalid saved player stats";
inline constexpr char INVALID_SAVED_REWARD_MASK[] = "Invalid saved reward mask";
inline constexpr char INVALID_SAVED_SEED_QUANTITY[] = "Invalid saved seed quantity";
inline constexpr char INVALID_TILLED_SOIL_ENTRY[] = "Invalid tilled soil entry";
inline constexpr char INVALID_TOWN_DIMENSIONS[] = "Invalid town dimensions";
inline constexpr char INVALID_TRAP_ENTRY[] = "Invalid trap entry";
inline constexpr char INVENTORYCAPACITY[] = "inventoryCapacity";
inline constexpr char INVENTORY_SLOT_EXCEEDS_SAVED_CAPACITY[] =
        "Inventory slot exceeds saved capacity";
inline constexpr char INVENTORY_SLOT_OUT_OF_RANGE[] = "Inventory slot out of range";
inline constexpr char ISMULTIPLAYER[] = "isMultiplayer";
inline constexpr char ITEM[] = "item";
inline constexpr char ITEMID[] = "itemId";
inline constexpr char ITEMS[] = "items";
inline constexpr char ITEM_AMOUNT_MUST_BE_BETWEEN_1_AND_65535[] =
        "Item amount must be between 1 and 65535.";
inline constexpr char I_DO_NOT_BUY_THAT_ANIMAL[] = "I do not buy that animal.";
inline constexpr char I_DO_NOT_BUY_THAT_PRODUCT[] = "I do not buy that product.";
inline constexpr char I_DO_NOT_SELL_THAT_ANIMAL[] = "I do not sell that animal.";
inline constexpr char I_DO_NOT_SELL_THAT_PRODUCT_CHECK_MY_CATALOG[] =
        "I do not sell that product. Check my catalog.";
inline constexpr char KILLED_PREFIX[] = "Killed ";
inline constexpr char KILL_ENEMIES[] = "kill_enemies";
inline constexpr char KILL_ENEMY[] = "kill_enemy";
inline constexpr char KIND[] = "kind";
inline constexpr char LAPIS_2[] = "lapis";
inline constexpr char LEVELS[] = "levels";
inline constexpr char LEVEL_FURNITURE[] = "level furniture";
inline constexpr char LEVEL_SEPARATOR[] = " level ";
inline constexpr char LOCAL_DATA_DOES_NOT_MATCH_THE_PLAYER_ZONE[] =
        "Local data does not match the player zone";
inline constexpr char LOOT[] = "loot";
inline constexpr char LUCK_MUST_BE_FINITE_AND_NONNEGATIVE[] = "Luck must be finite and nonnegative";
inline constexpr char MAPID[] = "mapId";
inline constexpr char MAPPATH[] = "mapPath";
inline constexpr char MAPS[] = "maps";
inline constexpr char MAP_DOES_NOT_CONTAIN_ANY_WALKABLE_SPAWN_TILE[] =
        "Map does not contain any walkable spawn tile";
inline constexpr char MAP_FILE_IS_OUTSIDE_THE_MAPS_DIRECTORY[] =
        "Map file is outside the maps directory";
inline constexpr char MAP_MUST_BE_IN_MAPS_PREDEFINED_OR_MAPS_CUSTOM[] =
        "Map must be in maps/predefined or maps/custom";
inline constexpr char MAP_PATH_CANNOT_CONTAIN_TRAVERSAL_COMPONENTS[] =
        "Map path cannot contain traversal components";
inline constexpr char MAP_TOML_NOT_FOUND_PREFIX[] = "Map TOML not found: ";
inline constexpr char MARKET[] = "market";
inline constexpr char MARNIE[] = "Marnie";
inline constexpr char MARNIE_2[] = "marnie";
inline constexpr char MAXENERGY[] = "maxEnergy";
inline constexpr char MAXHEALTH[] = "maxHealth";
inline constexpr char MAXIMUM_HEALTH_AND_ENERGY_MUST_BE_GREATER_THAN_ZERO[] =
        "Maximum health and energy must be greater than zero";
inline constexpr char MERCHANT[] = "Merchant";
inline constexpr char METALS[] = "metals";
inline constexpr char MILK[] = "milk";
inline constexpr char MINE[] = "mine";
inline constexpr char MINERALS[] = "minerals";
inline constexpr char MINE_LEVELS_PREFIX[] = "mine_levels[";
inline constexpr char MINE_LEVEL_MUST_BE_BETWEEN_1_AND_PREFIX[] =
        "Mine level must be between 1 and ";
inline constexpr char MINE_VISUALS_DO_NOT_MATCH_DUNGEON_LEVELS[] =
        "Mine visuals do not match dungeon levels";
inline constexpr char MISSING_ANIMAL_PROGRESS[] = "Missing animal progress";
inline constexpr char MISSING_CROP_PROGRESS[] = "Missing crop progress";
inline constexpr char MISSING_FLOOR_TILE_IN_PREFIX[] = "Missing floor tile in ";
inline constexpr char MISSING_INTERIOR_DATA[] = "Missing interior data";
inline constexpr char MISSING_OR_INVALID_TOML_ARRAY_PREFIX[] = "Missing or invalid TOML array: ";
inline constexpr char MISSING_OR_INVALID_TOML_BOOLEAN_PREFIX[] =
        "Missing or invalid TOML boolean: ";
inline constexpr char MISSING_OR_INVALID_TOML_STRING_PREFIX[] = "Missing or invalid TOML string: ";
inline constexpr char MISSING_OR_INVALID_TOML_TABLE_PREFIX[] = "Missing or invalid TOML table: ";
inline constexpr char MISSING_OR_ORPHANED_CHEST_INVENTORIES[] =
        "Missing or orphaned chest inventories";
inline constexpr char MISSING_OR_OUT_OF_RANGE_TOML_INTEGER_PREFIX[] =
        "Missing or out-of-range TOML integer: ";
inline constexpr char MISSING_PLAYER_PREVIEW_FOR_PREFIX[] = "Missing player preview for: ";
inline constexpr char MISSING_PLAYER_PREVIEW_IN_INDEX_FOR_PREFIX[] =
        "Missing player preview in index for: ";
inline constexpr char MISSING_PREFIX[] = "Missing ";
inline constexpr char MONEY[] = "money";
inline constexpr char NEEDSINTERACTION[] = "needsInteraction";
inline constexpr char NEGATIVE_ANIMAL_TIME_IN_PERSISTENCE_SNAPSHOT[] =
        "Negative animal time in persistence snapshot";
inline constexpr char NEGATIVE_CROP_TIME_IN_PERSISTENCE_SNAPSHOT[] =
        "Negative crop time in persistence snapshot";
inline constexpr char NEGATIVE_TIME[] = "Negative time";
inline constexpr char NEWLINE[] = "\n";
inline constexpr char NEWMESSAGES[] = "newMessages";
inline constexpr char NEXT_LEVEL[] = "next_level";
inline constexpr char NONE_2[] = "none";
inline constexpr char NOT_ENOUGH_INVENTORY_SPACE_NO_ITEMS_WERE_ADDED_USE_CHEAT_CLEAR_SLOT[] =
        "Not enough inventory space. No items were added. Use /cheat clear_slot N.";
inline constexpr char NO_GAME_EXISTS_WITH_THAT_CODE[] = "No game exists with that code";
inline constexpr char NO_POSITION_IS_AVAILABLE_FOR_THE_PLAYER[] =
        "No position is available for the player";
inline constexpr char NO_POSITION_IS_AVAILABLE_TO_RESUME_THE_GAME[] =
        "No position is available to resume the game";
inline constexpr char NO_RETURN_TILE_BELOW_PREFIX[] = "No return tile below ";
inline constexpr char NPC[] = "npc";
inline constexpr char NPCS[] = "npcs";
inline constexpr char OFFERS_YOU_SEPARATOR[] = " offers you ";
inline constexpr char OK_PREFIX[] = "[OK] ";
inline constexpr char ONLY_COMMUNITY_CENTER_CHEATS_ARE_CURRENTLY_AVAILABLE[] =
        "Only community center cheats are currently available.";
inline constexpr char ONLY_PLAYER_HOUSES_CAN_CONTAIN_UP_TO_4_BEDS[] =
        "only player houses can contain up to 4 beds";
inline constexpr char ORC[] = "orc";
inline constexpr char ORCS[] = "orcs";
inline constexpr char OR_REJECT_SEPARATOR[] = " or /reject ";
inline constexpr char OUT_OF_RANGE_NUMERIC_TOML_KEY_PREFIX[] = "Out-of-range numeric TOML key: ";
inline constexpr char OVERLAPPING_MINE_PASSAGES_IN_PREFIX[] = "Overlapping mine passages in ";
inline constexpr char PANTSCOLOR[] = "pantsColor";
inline constexpr char PANTSMODEL[] = "pantsModel";
inline constexpr char PARENT_DIRECTORY[] = "..";
inline constexpr char PENDING[] = ": pending";
inline constexpr char PENDING_COINS_PREFIX[] = "Pending coins: ";
inline constexpr char PENDING_SEPARATOR[] = " pending: ";
inline constexpr char PERFECT[] = "perfect";
inline constexpr char PERFECT_SUFFIX[] = " (perfect)";
inline constexpr char PICKAXE[] = "pickaxe";
inline constexpr char PIERRE[] = "Pierre";
inline constexpr char PIERRE_2[] = "pierre";
inline constexpr char PINK_JUNIMO_PUSHEE[] = "pink_junimo_pushee";
inline constexpr char PLAYER[] = "player";
inline constexpr char PLAYERPREVIEWS[] = "playerPreviews";
inline constexpr char PLAYERS[] = "players";
inline constexpr char PORTALS[] = "portals";
inline constexpr char PORT_ARGUMENT_SUFFIX[] = " <port>\n";
inline constexpr char POS[] = "pos";
inline constexpr char POSITION_OUTSIDE_PROTOCOL_RANGE[] = "Position outside protocol range";
inline constexpr char POTATO[] = "potato";
inline constexpr char POTATO_SEED[] = "potato_seed";
inline constexpr char POTTED_TREE[] = "potted_tree";
inline constexpr char PREDEFINED[] = "predefined";
inline constexpr char PROGRESS[] = "progress";
inline constexpr char PROJECTILES[] = "projectiles";
inline constexpr char PUMPKIN[] = "pumpkin";
inline constexpr char PUMPKIN_SEED[] = "pumpkin_seed";
inline constexpr char Q[] = "q";
inline constexpr char QUALITY[] = "quality";
inline constexpr char QUANTITY[] = "quantity";
inline constexpr char QUOTED_VALUE_SEPARATOR[] = "': ";
inline constexpr char QUOTING_CHARACTERS[] = " \"\\";
inline constexpr char R[] = "r";
inline constexpr char REGROWINGCROPS[] = "regrowingCrops";
inline constexpr char REJECTED_YOUR_GIFT_SUFFIX[] = " rejected your gift.";
inline constexpr char REMOVED_PREFIX[] = "Removed ";
inline constexpr char REMOVE_GOLD[] = "remove_gold";
inline constexpr char REWARDS[] = "rewards";
inline constexpr char REWARD_COINS_SUFFIX[] = " reward coins.";
inline constexpr char REWARD_PER_PLAYER_1_COW_AND_2_CHICKENS_OR_THEIR_PURCHASE_PRICE[] =
        "Reward per player: 1 cow and 2 chickens, or their purchase price if there is no room.";
inline constexpr char REWARD_PREFIX[] = "Reward: ";
inline constexpr char REWARD_THE_NEXT_DAY_BUY_AT_HALF_PRICE_AND_SELL_FOR_DOUBLE[] =
        "Reward the next day: buy at half price and sell for double for one day.";
inline constexpr char ROBIN[] = "Robin";
inline constexpr char ROBIN_2[] = "robin";
inline constexpr char ROBIN_ROTATION_EXCEEDS_THE_CATALOG_SIZE[] =
        "Robin rotation exceeds the catalog size";
inline constexpr char ROOM_NUMBER_MUST_BE_BETWEEN_1_AND_10[] =
        "Room number must be between 1 and 10";
inline constexpr char ROUND_TABLE[] = "round_table";
inline constexpr char SAVED_ENTITY_ID_EXHAUSTED[] = "Saved entity ID exhausted";
inline constexpr char INITIAL_PLAYER[] = "initialPlayer";
inline constexpr char SAVES[] = "saves";
inline constexpr char SCALLION[] = "scallion";
inline constexpr char SCALLION_SEED[] = "scallion_seed";
inline constexpr char SEEDS_OF_EACH_CROP_PER_PLAYER_SUFFIX[] = " seeds of each crop per player.";
inline constexpr char SEEDS_THAT_DO_NOT_FIT_REMAIN_PENDING_CHECK_REWARDS[] =
        "Seeds that do not fit remain pending. Check /rewards.";
inline constexpr char SELECT_AN_ITEM_IN_YOUR_INVENTORY_BEFORE_OFFERING_A_GIFT[] =
        "Select an item in your inventory before offering a gift.";
inline constexpr char SELLING_PREFIX[] = "Selling ";
inline constexpr char SENDER[] = "sender";
inline constexpr char SERVER[] = "Server";
inline constexpr char SERVER_ERROR_PREFIX[] = "Server error: ";
inline constexpr char SERVER_LISTENING_ON_PREFIX[] = "Server listening on ";
inline constexpr char SET_TO_SEPARATOR[] = " set to ";
inline constexpr char SHIRTMODEL[] = "shirtModel";
inline constexpr char SHOP_INTERIORS_REQUIRE_A_MERCHANT_POSITION[] =
        "shop interiors require a merchant position";
inline constexpr char SHOVEL[] = "shovel";
inline constexpr char SILVER_2[] = "silver";
inline constexpr char SIMPLE_FIRE_PLACE[] = "simple_fire_place";
inline constexpr char SIMPLE_LAMP[] = "simple_lamp";
inline constexpr char SKELETON[] = "skeleton";
inline constexpr char SKELETONS[] = "skeletons";
inline constexpr char SKULL[] = "skull";
inline constexpr char SLASH[] = "/";
inline constexpr char SLOT_MUST_BE_BETWEEN_1_AND_PREFIX[] = "Slot must be between 1 and ";
inline constexpr char SOCKET_ERROR_PREFIX[] = "Socket error: ";
inline constexpr char SPACE[] = " ";
inline constexpr char SPAWNED_PREFIX[] = "Spawned ";
inline constexpr char SPAWN_ANIMAL[] = "spawn_animal";
inline constexpr char SPAWN_ENEMY[] = "spawn_enemy";
inline constexpr char SQUARE_LAMP[] = "square_lamp";
inline constexpr char STATE[] = "state";
inline constexpr char STATIC_FURNITURE[] = "static furniture";
inline constexpr char STRAWBERRY[] = "strawberry";
inline constexpr char STRAWBERRY_SEED[] = "strawberry_seed";
inline constexpr char SURVIVE_A_ROOM_WITH_A_SKULL_WITHOUT_TAKING_DAMAGE[] =
        "Survive a room with a skull without taking damage.";
inline constexpr char SWORD[] = "sword";
inline constexpr char TABLE[] = "table";
inline constexpr char TELEPORTED_TO_PREFIX[] = "Teleported to ";
inline constexpr char TEXT[] = "text";
inline constexpr char TEXT_0_TO_65535[] = "0 to 65535)";
inline constexpr char TEXT_1_TO_4294967295[] = "1 to 4294967295)";
inline constexpr char TEXT_2_VAMPIRES_FROM_THE_SAME_PAIR[] = "2 vampires from the same pair.";
inline constexpr char TEXT_3_SKELETONS_FROM_CONSECUTIVE_ROOMS[] =
        "3 skeletons from consecutive rooms.";
inline constexpr char TEXT_4_ORCS_FROM_THE_SAME_GROUP[] = "4 orcs from the same group.";
inline constexpr char THAT_GAME_DOES_NOT_EXIST[] = "That game does not exist";
inline constexpr char THAT_PRODUCT_IS_NOT_A_COMMUNITY_CENTER_REQUIREMENT_CHECK_CENTER[] =
        "That product is not a community center requirement. Check /center.";
inline constexpr char THAT_REQUIREMENT_IS_ALREADY_COMPLETE_NOTHING_WAS_CONSUMED[] =
        "That requirement is already complete. Nothing was consumed.";
inline constexpr char THERE_ARE_NOT_ENOUGH_ANIMALS_ON_THE_FARM[] =
        "There are not enough animals on the farm.";
inline constexpr char THERE_IS_NOT_ENOUGH_INVENTORY_SPACE[] =
        "There is not enough inventory space.";
inline constexpr char THERE_IS_NO_ROOM_ON_THE_FARM_OR_THE_ANIMAL_LIMIT_WOULD[] =
        "There is no room on the farm or the animal limit would be exceeded.";
inline constexpr char THE_AMOUNT_MUST_BE_GREATER_THAN_ZERO[] =
        "The amount must be greater than zero.";
inline constexpr char THE_CLOCK_CANNOT_MOVE_BACKWARDS[] = "The clock cannot move backwards";
inline constexpr char THE_COMMUNITY_CENTER_IS_NOT_AVAILABLE[] =
        "The community center is not available.";
inline constexpr char THE_COMMUNITY_CENTER_IS_NOT_AVAILABLE_YET[] =
        "The community center is not available yet.";
inline constexpr char THE_DAY_CYCLE_IS_NOT_AVAILABLE[] = "The day cycle is not available.";
inline constexpr char THE_DONATION_COULD_NOT_BE_COMPLETED[] =
        "The donation could not be completed.";
inline constexpr char THE_DUNGEON_ENTRANCE_IS_INVALID[] = "The dungeon entrance is invalid";
inline constexpr char THE_GAME_HAS_ALREADY_BEEN_CREATED[] = "The game has already been created";
inline constexpr char THE_GAME_HAS_ALREADY_ENDED[] = "The game has already ended";
inline constexpr char THE_GAME_ID_INDEX_IS_RESERVED[] = "The game ID 'index' is reserved";
inline constexpr char THE_GAME_IS_ALREADY_ACTIVE[] = "The game is already active";
inline constexpr char THE_GAME_IS_FULL[] = "The game is full";
inline constexpr char THE_GAME_NAME_IS_REQUIRED[] = "The game name is required";
inline constexpr char THE_GIFT_WAS_CANCELLED_BECAUSE_THE_OFFERED_ITEM_IS_NO_LONGER_AVAILABLE[] =
        "The gift was cancelled because the offered item is no longer available.";
inline constexpr char THE_INTERIOR_DOES_NOT_BELONG_TO_A_SHOP[] =
        "the interior does not belong to a shop";
inline constexpr char THE_LOADED_DUNGEON_BELONGS_TO_ANOTHER_WORLD[] =
        "The loaded dungeon belongs to another world";
inline constexpr char THE_MAP_CANNOT_BE_EMPTY[] = "The map cannot be empty";
inline constexpr char THE_MAP_MUST_BE_RECTANGULAR[] = "The map must be rectangular";
inline constexpr char THE_MESSAGE_CANNOT_EXCEED_100_CHARACTERS[] =
        "The message cannot exceed 100 characters";
inline constexpr char THE_MESSAGE_CONTAINS_CONTROL_CHARACTERS[] =
        "The message contains control characters";
inline constexpr char THE_MINERAL_MUST_REQUIRE_AT_LEAST_ONE_HIT[] =
        "The mineral must require at least one hit";
inline constexpr char THE_PLAYER_DOES_NOT_EXIST_OR_IS_OFFLINE[] =
        "The player does not exist or is offline";
inline constexpr char THE_PLAYER_DOES_NOT_EXIST_OR_IS_OFFLINE_2[] =
        "The player does not exist or is offline.";
inline constexpr char THE_PRODUCT_HAS_AN_UNKNOWN_QUALITY[] = "The product has an unknown quality.";
inline constexpr char THE_SALE_WOULD_EXCEED_THE_GOLD_LIMIT[] =
        "The sale would exceed the gold limit.";
inline constexpr char THE_SLOT_IS_ALREADY_EMPTY[] = "The slot is already empty.";
inline constexpr char THE_TOWN_OR_ITS_CONNECTION_TO_THE_FARM_IS_INVALID[] =
        "The town or its connection to the farm is invalid";
inline constexpr char THE_VARIANT_DOES_NOT_BELONG_TO_A_CHICKEN[] =
        "The variant does not belong to a chicken";
inline constexpr char THE_VARIANT_DOES_NOT_BELONG_TO_A_COW[] =
        "The variant does not belong to a cow";
inline constexpr char TILE_SIZE[] = "tile_size";
inline constexpr char TILLEDSOIL[] = "tilledSoil";
inline constexpr char TILLED_SOIL[] = "tilled soil";
inline constexpr char TIME_ADVANCED_TO_THE_END_OF_THE_DAY_FOR_EVERYONE_CONFIRM_OK[] =
        "Time advanced to the end of the day for everyone. Confirm OK to start the next day and "
        "save.";
inline constexpr char TIME_CANNOT_MOVE_BACKWARDS[] = "Time cannot move backwards";
inline constexpr char TOML_CANNOT_REPRESENT_AN_UNSIGNED_INTEGER_ABOVE_INT64_MAX[] =
        "TOML cannot represent an unsigned integer above INT64_MAX";
inline constexpr char TOOLS_AND_BEDS_CANNOT_BE_GIVEN_AS_GIFTS[] =
        "Tools and beds cannot be given as gifts.";
inline constexpr char TOOLS_CANNOT_BE_DISCARDED_WITH_CLEAR_SLOT[] =
        "Tools cannot be discarded with clear_slot.";
inline constexpr char TOO_MANY_COMMUNITY_BUNDLES[] = "Too many community bundles";
inline constexpr char TOO_MANY_FURNITURE_ENTRIES[] = "too many furniture entries";
inline constexpr char TOO_MANY_PROTOCOL_ENTRIES_PREFIX[] = "Too many protocol entries: ";
inline constexpr char TOWN[] = "town";
inline constexpr char TOWN_BUILDING[] = "town.building";
inline constexpr char TOWN_BUILDING_DOOR[] = "town.building.door";
inline constexpr char TOWN_BUILDING_RETURN[] = "town.building.return";
inline constexpr char TOWN_DOOR_FARM[] = "town.door_farm";
inline constexpr char TOWN_DOOR_FARM_PREFIX[] = "town.door_farm[";
inline constexpr char TOWN_DOOR_MINES[] = "town.door_mines";
inline constexpr char TO_THE_FARM_SUFFIX[] = " to the farm.";
inline constexpr char TRACKED_AUTOMATICALLY_REWARD_25_MAXIMUM_HEALTH_AND_ENERGY[] =
        "Tracked automatically. Reward: +25% maximum health and energy.";
inline constexpr char TRADING_IS_NOT_AVAILABLE_YET[] = "Trading is not available yet.";
inline constexpr char TRAPS[] = "traps";
inline constexpr char TV[] = "tv";
inline constexpr char TYPE[] = "type";
inline constexpr char UNCHECKED_BOX_PREFIX[] = "[ ] ";
inline constexpr char UNEXPECTED_ERROR_IN_ACCEPTOR_PREFIX[] = "Unexpected error in Acceptor: ";
inline constexpr char UNEXPECTED_ERROR_PREFIX[] = "Unexpected error: ";
inline constexpr char UNEXPECTED_MESSAGE[] = "unexpected message";
inline constexpr char UNEXPECTED_NUMBER_OF_MINE_LEVELS[] = "Unexpected number of mine levels";
inline constexpr char UNEXPECTED_TUPLE_SIZE[] = "unexpected tuple size";
inline constexpr char UNKNOWN[] = "unknown";
inline constexpr char UNKNOWN_ANIMAL_TYPE[] = "Unknown animal type";
inline constexpr char UNKNOWN_ANIMAL_USE_COW_CHICKEN_BROWN_COW_WHITE_COW_BROWN_CHICKEN_WHITE[] =
        "Unknown animal. Use cow, chicken, brown_cow, white_cow, brown_chicken, white_chicken, "
        "blue_chicken o"
        "r void_chicken.";
inline constexpr char UNKNOWN_BUILDING_IN_PREFIX[] = "Unknown building in ";
inline constexpr char UNKNOWN_BUNDLE_USE_CROPS_METALS_ANIMALS_COMBAT_OR_MONEY[] =
        "Unknown bundle. Use crops, metals, animals, combat or money.";
inline constexpr char UNKNOWN_CHEAT_USE_CHEATS[] = "Unknown cheat. Use /cheats";
inline constexpr char UNKNOWN_CHEAT_USE_CHEATS_2[] = "Unknown cheat. Use /cheats.";
inline constexpr char UNKNOWN_COMMAND[] = "Unknown command";
inline constexpr char UNKNOWN_COMMUNITY_BUNDLE[] = "Unknown community bundle";
inline constexpr char UNKNOWN_COMMUNITY_CENTER_CHEAT[] = "Unknown community center cheat.";
inline constexpr char UNKNOWN_CROP_TYPE[] = "Unknown crop type";
inline constexpr char UNKNOWN_DECORATION_IN_PREFIX[] = "Unknown decoration in ";
inline constexpr char UNKNOWN_DESTINATION_USE_FARM_TOWN_HOME_CENTER_PIERRE_MARNIE_ROBIN_CLINT_OR[] =
        "Unknown destination. Use farm, town, home, center, pierre, marnie, robin, clint or mine.";
inline constexpr char UNKNOWN_ENEMY_STATE[] = "Unknown enemy state";
inline constexpr char UNKNOWN_ENEMY_USE_SKELETON_ORC_VAMPIRE_MALE_VAMPIRE_FEMALE_VAMPIRE_PAIR_OR[] =
        "Unknown enemy. Use skeleton, orc, vampire_male, vampire_female, vampire_pair or skull.";
inline constexpr char UNKNOWN_ERROR_IN_ACCEPTOR_PREFIX[] = "Unknown error in Acceptor.\n";
inline constexpr char UNKNOWN_ERROR_IN_CLIENT_HANDLER[] = "Unknown error in ClientHandler.\n";
inline constexpr char UNKNOWN_ERROR_IN_CLIENT_SENDER[] = "Unknown error in ClientSender.\n";
inline constexpr char UNKNOWN_ERROR_IN_GAME_PREFIX[] = "Unknown error in Game\n";
inline constexpr char UNKNOWN_ERROR_JOINING_CLIENTHANDLER_PREFIX[] =
        "Unknown error joining ClientHandler.\n";
inline constexpr char UNKNOWN_ERROR_JOINING_CLIENT_DURING_REAP_PREFIX[] =
        "Unknown error joining client during reap.\n";
inline constexpr char UNKNOWN_ERROR_STOPPING_CLIENTHANDLER_PREFIX[] =
        "Unknown error stopping ClientHandler.\n";
inline constexpr char UNKNOWN_FARM_TEXTURE_ID[] = "unknown farm texture_id";
inline constexpr char UNKNOWN_FLAME_TYPE[] = "Unknown flame type";
inline constexpr char UNKNOWN_FLOOR_TEXTURE_IN_PREFIX[] = "Unknown floor texture in ";
inline constexpr char UNKNOWN_FRAME_PIECE[] = "Unknown frame piece";
inline constexpr char UNKNOWN_FRAME_PIECE_IN_PREFIX[] = "Unknown frame piece in ";
inline constexpr char UNKNOWN_INTERIOR[] = "Unknown interior";
inline constexpr char UNKNOWN_INTERIOR_LOCATION[] = "Unknown interior location";
inline constexpr char UNKNOWN_ITEM_USE_CHEAT_ITEMS[] =
        "Unknown item. Use /cheat items to see the available items.";
inline constexpr char UNKNOWN_PLAYER_ID[] = "Unknown player ID";
inline constexpr char UNKNOWN_PORTAL_TYPE[] = "Unknown portal type";
inline constexpr char UNKNOWN_QUALITY[] = "Unknown quality.";
inline constexpr char UNKNOWN_QUALITY_USE_NONE_BASE_GOOD_EXCELLENT_INCREDIBLE_OR_PERFECT[] =
        "Unknown quality. Use none, base, good, excellent, incredible or perfect.";
inline constexpr char UNKNOWN_TRAP_STATE[] = "Unknown trap state";
inline constexpr char UNKNOWN_ZONE_TYPE_PREFIX[] = "Unknown zone type: ";
inline constexpr char UNSUPPORTED_BUILDING_IN_FARM_BUILDINGS_PREFIX[] =
        "Unsupported building in farm.buildings[";
inline constexpr char UNSUPPORTED_TOWN_BUILDING_ID[] = "Unsupported town building ID";
inline constexpr char UNWALKABLE[] = "unwalkable";
inline constexpr char USAGE_ACCEPT_CHARACTER_NAME[] = "Usage: /accept @character_name";
inline constexpr char USAGE_BUY_PRODUCT_AMOUNT_1_TO_65535[] =
        "Usage: /buy product amount (1 to 65535)";
inline constexpr char USAGE_CANCEL_GIFT[] = "Usage: /cancel_gift";
inline constexpr char USAGE_CATALOG[] = "Usage: /catalog";
inline constexpr char USAGE_CENTER_CROPS_METALS_ANIMALS_COMBAT_MONEY[] =
        "Usage: /center [crops|metals|animals|combat|money]";
inline constexpr char USAGE_CHARACTER_NAME_MESSAGE[] = "Usage: @character_name message";
inline constexpr char USAGE_CHEATS[] = "Usage: /cheats";
inline constexpr char USAGE_CHEAT_CLEAR_SLOT_SLOT_1_TO_INVENTORY_CAPACITY[] =
        "Usage: /cheat clear_slot slot (1 to inventory capacity)";
inline constexpr char USAGE_CHEAT_COMPLETE_BUNDLE_IDENTIFIER[] =
        "Usage: /cheat complete_bundle identifier";
inline constexpr char
        USAGE_CHEAT_GIVE_PRODUCT_AMOUNT_NONE_BASE_GOOD_EXCELLENT_INCREDIBLE_PERFECT[] =
                "Usage: /cheat give product amount [none|base|good|excellent|incredible|perfect]";
inline constexpr char USAGE_CHEAT_PREFIX[] = "Usage: /cheat ";
inline constexpr char USAGE_CHEAT_SPAWN_ANIMAL_COW_CHICKEN_WHITE_COW_BLUE_CHICKEN_AMOUNT_1[] =
        "Usage: /cheat spawn_animal cow|chicken|white_cow|blue_chicken|... amount (1 to 65535)";
inline constexpr char
        USAGE_CHEAT_SPAWN_ENEMY_SKELETON_ORC_VAMPIRE_MALE_VAMPIRE_FEMALE_VAMPIRE_PAIR[] =
                "Usage: /cheat spawn_enemy "
                "skeleton|orc|vampire_male|vampire_female|vampire_pair|skull [amount] (1 to"
                " 256)";
inline constexpr char USAGE_CHEAT_WARP_FARM_TOWN_HOME_CENTER_PIERRE_MARNIE_ROBIN_CLINT_MINE[] =
        "Usage: /cheat warp farm|town|home|center|pierre|marnie|robin|clint|mine [level]";
inline constexpr char USAGE_DONATE_COINS_AMOUNT_GREATER_THAN_ZERO[] =
        "Usage: /donate_coins amount (greater than zero)";
inline constexpr char USAGE_DONATE_PRODUCT_AMOUNT_GREATER_THAN_ZERO[] =
        "Usage: /donate product amount (greater than zero)";
inline constexpr char USAGE_GIFT_CHARACTER_NAME_AMOUNT_1_TO_65535[] =
        "Usage: /gift @character_name [amount] (1 to 65535)";
inline constexpr char USAGE_PLAYERS[] = "Usage: /players";
inline constexpr char USAGE_PREFIX[] = "Usage: ";
inline constexpr char USAGE_REJECT_CHARACTER_NAME[] = "Usage: /reject @character_name";
inline constexpr char USAGE_REWARDS[] = "Usage: /rewards";
inline constexpr char USAGE_SELL_PRODUCT_AMOUNT_1_TO_65535[] =
        "Usage: /sell product amount (1 to 65535)";
inline constexpr char USERS[] = "users";
inline constexpr char USE_CHEATS_TO_SEE_THE_COMMANDS[] = "Use /cheats to see the commands";
inline constexpr char VAMPIRES[] = "vampires";
inline constexpr char VAMPIRE_FEMALE[] = "vampire_female";
inline constexpr char VAMPIRE_MALE[] = "vampire_male";
inline constexpr char VAMPIRE_PAIR[] = "vampire_pair";
inline constexpr char VISITID[] = "visitId";
inline constexpr char VISUAL_ELEMENT_OUTSIDE_PREFIX[] = "Visual element outside ";
inline constexpr char VITAL_AMOUNT_MUST_BE_BETWEEN_0_AND_65535[] =
        "Vital amount must be between 0 and 65535.";
inline constexpr char VOID_CHICKEN[] = "void_chicken";
inline constexpr char WALKABLE[] = "walkable";
inline constexpr char WARP[] = "warp";
inline constexpr char WATERING_CAN[] = "watering_can";
inline constexpr char WATTERED[] = "wattered";
inline constexpr char WELCOME_CENTER_LISTS_THE_BUNDLES_CENTER_METALS_SHOWS_THE_DETAILS[] =
        "Welcome! /center lists the bundles; /center metals shows the details.";
inline constexpr char WHITE_CHICKEN[] = "white_chicken";
inline constexpr char WHITE_COW[] = "white_cow";
inline constexpr char WIDTH[] = "width";
inline constexpr char X[] = "x";
inline constexpr char Y[] = "y";
inline constexpr char YELLOW_JUNIMO_PUSHEE[] = "yellow_junimo_pushee";
inline constexpr char YOUR_GIFT_WAS_CANCELLED_BECAUSE_THE_OFFERED_ITEM_CHANGED[] =
        "Your gift was cancelled because the offered item changed.";
inline constexpr char YOUR_HOUSE_IS_NOT_AVAILABLE[] = "Your house is not available.";
inline constexpr char YOUR_INVENTORY_HAS_NO_ROOM_FOR_THE_GIFT_MAKE_SPACE_AND_ACCEPT[] =
        "Your inventory has no room for the gift. Make space and accept again, or reject it.";
inline constexpr char YOU_ALREADY_HAVE_A_PENDING_GIFT_WAIT_FOR_A_RESPONSE_OR_USE[] =
        "You already have a pending gift. Wait for a response or use /cancel_gift.";
inline constexpr char YOU_ARE_ALREADY_CONNECTED_TO_THIS_GAME[] =
        "You are already connected to this game";
inline constexpr char YOU_BOUGHT_PREFIX[] = "You bought ";
inline constexpr char YOU_CANCELLED_YOUR_GIFT[] = "You cancelled your gift.";
inline constexpr char YOU_CANNOT_DONATE_RIGHT_NOW[] = "You cannot donate right now.";
inline constexpr char YOU_CANNOT_GIVE_YOURSELF_A_GIFT[] = "You cannot give yourself a gift.";
inline constexpr char YOU_CANNOT_TRADE_RIGHT_NOW[] = "You cannot trade right now.";
inline constexpr char YOU_DONATED_PREFIX[] = "You donated ";
inline constexpr char YOU_DO_NOT_HAVE_A_PLAYER_IN_THIS_GAME[] =
        "You do not have a player in this game";
inline constexpr char YOU_DO_NOT_HAVE_ENOUGH_COINS_NO_COINS_WERE_DEDUCTED[] =
        "You do not have enough coins. No coins were deducted.";
inline constexpr char YOU_DO_NOT_HAVE_ENOUGH_GOLD[] = "You do not have enough gold.";
inline constexpr char YOU_DO_NOT_HAVE_ENOUGH_ITEMS_OF_THE_REQUIRED_QUALITY_NO_ITEMS[] =
        "You do not have enough items of the required quality. No items were consumed.";
inline constexpr char YOU_DO_NOT_HAVE_ENOUGH_OF_THAT_PRODUCT[] =
        "You do not have enough of that product.";
inline constexpr char YOU_DO_NOT_HAVE_THAT_AMOUNT_IN_THE_SELECTED_SLOT[] =
        "You do not have that amount in the selected slot.";
inline constexpr char YOU_HAVE_NO_OUTGOING_GIFT_TO_CANCEL[] =
        "You have no outgoing gift to cancel.";
inline constexpr char YOU_HAVE_NO_PENDING_GIFT_FROM_THAT_PLAYER[] =
        "You have no pending gift from that player.";
inline constexpr char YOU_JOINED_THE_GAME[] = "You joined the game";
inline constexpr char YOU_MOVED_AWAY_FROM_THE_MERCHANT_APPROACH_AND_INTERACT_AGAIN[] =
        "You moved away from the merchant. Approach and interact again.";
inline constexpr char YOU_RECEIVED_PREFIX[] = "You received ";
inline constexpr char YOU_REJECTED_THE_GIFT_FROM_PREFIX[] = "You rejected the gift from ";
inline constexpr char YOU_SOLD_PREFIX[] = "You sold ";
inline constexpr char ZONEDATA[] = "zoneData";

inline constexpr unsigned int OUT_QUEUE_SIZE = 8;
inline constexpr unsigned int COMMAND_QUEUE_SIZE = 256;

inline constexpr int BED_SLEEP_OFFSET_Y = -22;
inline constexpr int BED_INTERACTION_RANGE = 22;
inline constexpr int MERCHANT_INTERACTION_RANGE = 32;

inline constexpr int SAVED_POTTED_PLANT_WIDTH = 28;
inline constexpr int SAVED_JUNIMO_PLUSH_WIDTH = 14;
inline constexpr int SAVED_BROWN_SOFA_SIDE_WIDTH = 30;
inline constexpr int SAVED_BROWN_SOFA_FRONT_WIDTH = 48;

inline constexpr uint8_t INITIAL_SLOT = 0;
inline constexpr uint8_t MAX_HOUSES = 4;
}  // namespace server_constants

#define SERVER_MAP_LEVEL_COUNT_ASSERTION \
    " editor and server needs to share te quantity of levels on the mine "
