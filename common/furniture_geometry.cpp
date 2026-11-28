#include "furniture_geometry.h"

#include "furniture_constants.h"

FurnitureGeometry furnitureGeometry(FurnitureId type, Direction direction) {
    const bool sideways = direction == Direction::Left || direction == Direction::Right;
    switch (type) {
        case FurnitureId::Chair: return furniture_constants::CHAIR;
        case FurnitureId::Table: return furniture_constants::TABLE;
        case FurnitureId::Bed: return furniture_constants::BED;
        case FurnitureId::BedSheet: return furniture_constants::BED_SHEET;
        case FurnitureId::Bonsai:
        case FurnitureId::PottedTree: return furniture_constants::POTTED_PLANT;
        case FurnitureId::BlueArmCouch:
        case FurnitureId::BrownArmCouch: return furniture_constants::ARM_COUCH;
        case FurnitureId::Tv: return furniture_constants::TV;
        case FurnitureId::BeigeRug: return furniture_constants::BEIGE_RUG;
        case FurnitureId::BlueRug: return furniture_constants::BLUE_RUG;
        case FurnitureId::ClockFirePlace:
        case FurnitureId::CatFirePlace:
        case FurnitureId::SimpleFirePlace: return furniture_constants::FIREPLACE;
        case FurnitureId::BlueJunimoPushee:
        case FurnitureId::GreenJunimoPushee:
        case FurnitureId::YellowJunimoPushee:
        case FurnitureId::PinkJunimoPushee: return furniture_constants::JUNIMO_PLUSH;
        case FurnitureId::SimpleLamp: return furniture_constants::SIMPLE_LAMP;
        case FurnitureId::SquareLamp: return furniture_constants::SQUARE_LAMP;
        case FurnitureId::BookShelf: return furniture_constants::BOOKSHELF;
        case FurnitureId::RoundTable: return furniture_constants::ROUND_TABLE;
        case FurnitureId::GreenStool: return furniture_constants::GREEN_STOOL;
        case FurnitureId::BrownSofa: return sideways ? furniture_constants::BROWN_SOFA_SIDE : furniture_constants::BROWN_SOFA_FRONT;
        case FurnitureId::Chest: return furniture_constants::CHEST;
        case FurnitureId::PierreShopShelf: return sideways ? furniture_constants::PIERRE_SHOP_SHELF_SIDE : furniture_constants::PIERRE_SHOP_SHELF_FRONT;
        case FurnitureId::PierreCashRegister: return furniture_constants::PIERRE_CASH_REGISTER;
        case FurnitureId::PierreProductBin: return furniture_constants::PIERRE_PRODUCT_BIN;
        case FurnitureId::MarnieGrass: return furniture_constants::MARNIE_GRASS;
        case FurnitureId::CashRegister:
        case FurnitureId::RobinCashRegister: return furniture_constants::SHOP_CASH_REGISTER;
        case FurnitureId::ClintsChair: return furniture_constants::CLINTS_CHAIR;
        case FurnitureId::RobinPlantTable: return furniture_constants::ROBIN_PLANT_TABLE;
    }
    return furniture_constants::NO_GEOMETRY;
}
