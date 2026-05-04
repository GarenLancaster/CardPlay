#ifndef __CARDNODE_H__
#define __CARDNODE_H__

#include "cocos2d.h"
#include "GameModel.h"
#include "GameConfig.h"

using namespace cocos2d;

class CardNode
{
public:
    // 根据卡牌数据创建可视化节点（从 res 目录加载图片）
    static Node* createCardNode(const CardData& data, const Vec2& pos, float cardWidth, float cardHeight);
};

#endif // __CARDNODE_H__
