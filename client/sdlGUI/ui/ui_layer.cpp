#include "ui_layer.h"

UiLayer::~UiLayer() = default;

bool UiLayer::visible() const { return true; }

void UiLayer::update(const State&) {}

void UiLayer::draw(const RenderInfo&) {}

Focus UiLayer::handle(const InputEvent&, Out&) { return Focus::Keep; }

void UiLayer::on_focus() {}

void UiLayer::on_blur() {}

FocusWish UiLayer::focus_wish() const { return FocusWish::None; }

bool UiLayer::wants_quit() const { return false; }

bool UiLayer::focused() const { return has_focus; }
