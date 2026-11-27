#pragma once

#include <Geode/Geode.hpp>

// A one-frame loading screen shown between the two levels
class SwapLayer : public cocos2d::CCLayer {
public:
    static cocos2d::CCScene* scene();

protected:
    bool init() override;
    void onNextFrame(float);
};
