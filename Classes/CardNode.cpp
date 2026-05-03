#include "CardNode.h"
#include "cocos2d.h"

using namespace cocos2d;

static std::string rankToStringInternal(int rank)
{
    if (rank == 1) return "A";
    if (rank == 11) return "J";
    if (rank == 12) return "Q";
    if (rank == 13) return "K";
    return std::to_string(rank);
}

Node* CardNode::createCardNode(const CardData& data, const Vec2& pos, float cardWidth, float cardHeight)
{
    auto root = Node::create();
    root->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    root->setPosition(pos);

    // 卡牌底图
    auto bg = Sprite::create("res/card_general.png");
    if (bg)
    {
        float scaleX = cardWidth / bg->getContentSize().width;
        float scaleY = cardHeight / bg->getContentSize().height;
        bg->setScale(scaleX, scaleY);
        bg->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        root->addChild(bg, 0);
    }

    // 黑桃、梅花使用黑色；红桃、方块使用红色
    std::string color = (data.suit == 'D' || data.suit == 'H') ? "red" : "black";
    std::string rankStr = rankToStringInternal(data.rank);

    // 中间的大数字
    std::string bigPath = "res/number/big_" + color + "_" + rankStr + ".png";
    auto bigNumSprite = Sprite::create(bigPath);
    if (bigNumSprite)
    {
        float targetH = cardHeight * 0.6f;
        float s = targetH / bigNumSprite->getContentSize().height;
        bigNumSprite->setScale(s);
        bigNumSprite->setPosition(Vec2(0, -8));
        root->addChild(bigNumSprite, 2);
    }

    // 左上角的小数字
    std::string smallPath = "res/number/small_" + color + "_" + rankStr + ".png";
    auto smallNumSprite = Sprite::create(smallPath);
    if (smallNumSprite)
    {
        smallNumSprite->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
        float cornerX = -cardWidth * 0.5f + 10.0f;
        float cornerY = cardHeight * 0.5f - 8.0f;
        smallNumSprite->setPosition(Vec2(cornerX, cornerY));
        float scaleSmall = (cardWidth * 0.12f) / smallNumSprite->getContentSize().width;
        smallNumSprite->setScale(scaleSmall);
        root->addChild(smallNumSprite, 3);
    }

    // 右上角花色图标
    std::string suitFile;
    switch (data.suit)
    {
    case 'C': suitFile = "res/suits/club.png"; break;
    case 'D': suitFile = "res/suits/diamond.png"; break;
    case 'H': suitFile = "res/suits/heart.png"; break;
    case 'S': suitFile = "res/suits/spade.png"; break;
    default: suitFile = "res/suits/club.png"; break;
    }
    auto suitSprite = Sprite::create(suitFile);
    if (suitSprite)
    {
        suitSprite->setAnchorPoint(Vec2::ANCHOR_TOP_RIGHT);
        float sx = cardWidth * 0.5f - 12.0f;
        float sy = cardHeight * 0.5f - 8.0f;
        suitSprite->setPosition(Vec2(sx, sy));
        float scaleSuit = (cardWidth * 0.12f) / suitSprite->getContentSize().width * 0.5f;
        suitSprite->setScale(scaleSuit);
        root->addChild(suitSprite, 3);
    }

    // 根节点由控制器加入场景
    return root;
}
