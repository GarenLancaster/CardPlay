#include "CardNode.h"

using namespace cocos2d;

namespace
{
    void fitSpriteToTargetMaxSide(Sprite* sprite, float targetMaxSide)
    {
        if (!sprite)
        {
            return;
        }

        const Size size = sprite->getContentSize();
        const float sourceMaxSide = std::max(size.width, size.height);
        if (sourceMaxSide <= 0.0f)
        {
            return;
        }

        // 先按原图的最大边归一化，再统一缩放到相同的视觉尺寸
        const float scale = targetMaxSide / sourceMaxSide;
        sprite->setScale(scale);
    }
}

Node* CardNode::createCardNode(const CardData& data, const Vec2& pos, float cardWidth, float cardHeight)
{
    auto root = Node::create();
    root->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    root->setPosition(pos);

    // 卡牌底图
    auto bg = Sprite::create(GameConfig::CardBaseImage());
    if (bg)
    {
        float scaleX = cardWidth / bg->getContentSize().width;
        float scaleY = cardHeight / bg->getContentSize().height;
        bg->setScale(scaleX, scaleY);
        bg->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        root->addChild(bg, 0);
    }

    const std::string color = GameConfig::IsRedSuit(data.suit) ? "red" : "black";
    const std::string rankStr = GameConfig::RankToString(data.rank);

    // 中间的大数字
    auto bigNumSprite = Sprite::create(GameConfig::BigNumberImage(color, rankStr));
    if (bigNumSprite)
    {
        float targetH = cardHeight * 0.5f;
        float s = targetH / bigNumSprite->getContentSize().height;
        bigNumSprite->setScale(s);
        bigNumSprite->setPosition(Vec2(0, -15));
        root->addChild(bigNumSprite, 2);
    }

    // 左上角的小数字
    auto smallNumSprite = Sprite::create(GameConfig::SmallNumberImage(color, rankStr));
    if (smallNumSprite)
    {
        smallNumSprite->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
        float cornerX = -cardWidth * 0.5f + 10.0f;
        float cornerY = cardHeight * 0.5f - 8.0f;
        smallNumSprite->setPosition(Vec2(cornerX, cornerY));
        fitSpriteToTargetMaxSide(smallNumSprite, cardWidth * 0.25f);
        root->addChild(smallNumSprite, 3);
    }

    // 右上角花色图标
    auto suitSprite = Sprite::create(GameConfig::SuitImage(data.suit));
    if (suitSprite)
    {
        suitSprite->setAnchorPoint(Vec2::ANCHOR_TOP_RIGHT);
        float sx = cardWidth * 0.5f - 12.0f;
        float sy = cardHeight * 0.5f - 8.0f;
        suitSprite->setPosition(Vec2(sx, sy));

        // 先把不同尺寸的花色图按同一最大边归一化，再与数字使用同样的视觉尺寸
        fitSpriteToTargetMaxSide(suitSprite, cardWidth * 0.25f);
        root->addChild(suitSprite, 3);
    }

    // 根节点由控制器加入场景
    return root;
}
