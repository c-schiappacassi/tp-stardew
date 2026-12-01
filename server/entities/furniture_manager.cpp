#include "furniture_manager.h"

const FurnitureManager::DefinitionMap& FurnitureManager::definitions() {
    static const DefinitionMap catalogue{
            {{FurnitureId::Chair, Direction::None}, {16, CollisionBox{16, 16}, true}},
            {{FurnitureId::Table, Direction::None}, {32, CollisionBox{32, 32}, true}},
            {{FurnitureId::Bed, Direction::None}, {32, CollisionBox{22, 32}, true}},
            {{FurnitureId::BedSheet, Direction::None}, {32, CollisionBox{0, 0}, false}},
            {{FurnitureId::Bonsai, Direction::None}, {32, CollisionBox{28, 14}, true}},
            {{FurnitureId::PottedTree, Direction::None}, {32, CollisionBox{28, 14}, true}},
            {{FurnitureId::BlueArmCouch, Direction::None}, {32, CollisionBox{32, 24}, true}},
            {{FurnitureId::BrownArmCouch, Direction::None}, {32, CollisionBox{32, 24}, true}},
            {{FurnitureId::Tv, Direction::None}, {26, CollisionBox{26, 26}, true}},
            {{FurnitureId::BeigeRug, Direction::None}, {24, CollisionBox{24, 20}, false}},
            {{FurnitureId::BlueRug, Direction::None}, {37, CollisionBox{37, 28}, false}},
            {{FurnitureId::ClockFirePlace, Direction::None}, {32, CollisionBox{32, 20}, true}},
            {{FurnitureId::CatFirePlace, Direction::None}, {32, CollisionBox{32, 20}, true}},
            {{FurnitureId::SimpleFirePlace, Direction::None}, {32, CollisionBox{32, 20}, true}},
            {{FurnitureId::BlueJunimoPushee, Direction::None}, {16, CollisionBox{14, 12}, true}},
            {{FurnitureId::GreenJunimoPushee, Direction::None}, {16, CollisionBox{14, 12}, true}},
            {{FurnitureId::YellowJunimoPushee, Direction::None}, {16, CollisionBox{14, 12}, true}},
            {{FurnitureId::PinkJunimoPushee, Direction::None}, {16, CollisionBox{14, 12}, true}},
            {{FurnitureId::SimpleLamp, Direction::None}, {16, CollisionBox{12, 10}, true}},
            {{FurnitureId::SquareLamp, Direction::None}, {16, CollisionBox{14, 12}, true}},
            {{FurnitureId::BookShelf, Direction::None}, {32, CollisionBox{32, 16}, true}},
            {{FurnitureId::RoundTable, Direction::None}, {32, CollisionBox{32, 30}, true}},
            {{FurnitureId::GreenStool, Direction::None}, {16, CollisionBox{16, 12}, true}},
            {{FurnitureId::BrownSofa, Direction::None}, {48, CollisionBox{48, 24}, true}},
            {{FurnitureId::BrownSofa, Direction::Left}, {32, CollisionBox{30, 40}, true}},
            {{FurnitureId::BrownSofa, Direction::Right}, {32, CollisionBox{30, 40}, true}},
            {{FurnitureId::Chest, Direction::None}, {16, CollisionBox{16, 16}, true}},
            {{FurnitureId::PierreShopShelf, Direction::None}, {96, CollisionBox{96, 26}, true}},
            {{FurnitureId::PierreShopShelf, Direction::Left}, {32, CollisionBox{32, 80}, true}},
            {{FurnitureId::PierreShopShelf, Direction::Right}, {32, CollisionBox{32, 80}, true}},
            {{FurnitureId::PierreCashRegister, Direction::None}, {96, CollisionBox{96, 16}, true}},
            {{FurnitureId::PierreProductBin, Direction::None}, {32, CollisionBox{30, 26}, true}},
            {{FurnitureId::MarnieGrass, Direction::None}, {16, CollisionBox{16, 16}, true}},
            {{FurnitureId::CashRegister, Direction::None}, {48, CollisionBox{48, 16}, true}},
            {{FurnitureId::RobinCashRegister, Direction::None}, {48, CollisionBox{48, 16}, true}},
            {{FurnitureId::ClintsChair, Direction::None}, {16, CollisionBox{16, 16}, true}},
            {{FurnitureId::RobinPlantTable, Direction::None}, {16, CollisionBox{14, 30}, true}},
    };
    return catalogue;
}

const FurnitureDefinition& FurnitureManager::definitionFor(FurnitureId type, Direction direction) {
    static const FurnitureDefinition missingDefinition{0, CollisionBox{0, 0}, false};

    const auto& catalogue = definitions();
    auto found = catalogue.find({type, direction});
    if (found == catalogue.end() && direction != Direction::None)
        found = catalogue.find({type, Direction::None});
    if (found != catalogue.end()) {
        return found->second;
    }
    return missingDefinition;
}
