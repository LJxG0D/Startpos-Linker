#include "SwapLayer.hpp"
#include "Switcher.hpp"

using namespace geode::prelude;

CCScene* SwapLayer::scene() {
    auto scene = CCScene::create();

    auto layer = new SwapLayer();
    if (layer->init()) {
        layer->autorelease();
        scene->addChild(layer);
    }
    else {
        delete layer;
    }

    return scene;
}

bool SwapLayer::init() {
    if (!CCLayer::init()) return false;

    auto label = CCLabelBMFont::create("Switching...", "bigFont.fnt");
    label->setScale(.6f);
    label->setPosition(CCDirector::get()->getWinSize() / 2);
    this->addChild(label);

    // scheduled selectors only start running once this scene is on screen
    this->scheduleOnce(schedule_selector(SwapLayer::onNextFrame), 0.f);

    return true;
}

void SwapLayer::onNextFrame(float) {
    Switcher::get().finishSwap();
}
