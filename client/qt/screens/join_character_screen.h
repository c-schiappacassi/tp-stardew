#pragma once

#include "character_screen.h"

class JoinCharacterScreen: public CharacterScreen {
    Q_OBJECT

public:
    explicit JoinCharacterScreen(QWidget* parent = nullptr);

private:
    void confirm() override;
};
