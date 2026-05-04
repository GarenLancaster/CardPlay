#ifndef __GAMECONFIG_H__
#define __GAMECONFIG_H__

#include "cocos2d.h"
#include <string>

namespace GameConfig
{
    // 设计分辨率与整体布局
    constexpr float kDesignWidth = 1080.0f;
    constexpr float kDesignHeight = 2080.0f;
    constexpr float kMainAreaHeight = 1500.0f;
    constexpr float kPileAreaHeight = 580.0f;

    // 卡牌尺寸与动画时长
    constexpr float kCardWidth = 140.0f;
    constexpr float kCardHeight = 220.0f;
    constexpr float kAnimTime = 0.22f;

    // 统一颜色配置
    inline cocos2d::Color4B OuterBackgroundColor() { return cocos2d::Color4B(138, 138, 138, 255); }
    inline cocos2d::Color4B BoardBackgroundColor() { return cocos2d::Color4B(181, 122, 63, 255); }
    inline cocos2d::Color4B HandBackgroundColor() { return cocos2d::Color4B(149, 30, 141, 255); }

    // 统一布局配置
    inline float BoardTopY() { return kPileAreaHeight + kMainAreaHeight - 260.0f; }
    inline float BoardOverlapY() { return -kCardHeight*2/3.0f; }
    inline float BoardLeftX(const cocos2d::Size& size) { return size.width * 0.28f; }
    inline float BoardRightX(const cocos2d::Size& size) { return size.width * 0.72f; }
    inline float HandY() { return kPileAreaHeight * 0.5f; }
    inline float HandLeftX(const cocos2d::Size& size) { return size.width * 0.35f; }
    inline float HandRightX(const cocos2d::Size& size) { return size.width * 0.65f; }
    inline float HandTopOffsetX() { return kCardWidth * 2.0f / 3.0f; }

    inline float UndoButtonX(const cocos2d::Size& size) { return size.width - 120.0f; }
    inline float UndoButtonY() { return kPileAreaHeight * 0.5f; }

    // 资源路径统一管理
    inline std::string CardDataFile() { return "cardData.json"; }
    inline std::string CardBaseImage() { return "res/card_general.png"; }
    inline std::string BigNumberImage(const std::string& color, const std::string& rank) { return "res/number/big_" + color + "_" + rank + ".png"; }
    inline std::string SmallNumberImage(const std::string& color, const std::string& rank) { return "res/number/small_" + color + "_" + rank + ".png"; }
    inline std::string SuitImage(char suit)
    {
        switch (suit)
        {
        case 'C': return "res/suits/club.png";
        case 'D': return "res/suits/diamond.png";
        case 'H': return "res/suits/heart.png";
        case 'S': return "res/suits/spade.png";
        default: return "res/suits/club.png";
        }
    }

    inline std::string RankToString(int rank)
    {
        if (rank == 1) return "A";
        if (rank == 11) return "J";
        if (rank == 12) return "Q";
        if (rank == 13) return "K";
        return std::to_string(rank);
    }

    inline bool IsRedSuit(char suit)
    {
        return suit == 'D' || suit == 'H';
    }
}

#endif // __GAMECONFIG_H__
