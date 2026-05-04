#include "GameView.h"

using namespace cocos2d;

GameView::GameView(Scene* scene)
: _scene(scene)
{
}

void GameView::setupGameUI(const std::function<void()>& onUndo)
{
    const Size size = Director::getInstance()->getVisibleSize();

    // 外围灰色边框
    auto overallBg = LayerColor::create(GameConfig::OuterBackgroundColor());
    _scene->addChild(overallBg, -10);

    // 主牌区背景
    auto boardBg = LayerColor::create(GameConfig::BoardBackgroundColor(), size.width, GameConfig::kMainAreaHeight);
    boardBg->setPosition(Vec2(0, GameConfig::kPileAreaHeight));
    _scene->addChild(boardBg, -5);

    // 底部手牌区背景
    auto handBg = LayerColor::create(GameConfig::HandBackgroundColor(), size.width, GameConfig::kPileAreaHeight);
    handBg->setPosition(Vec2::ZERO);
    _scene->addChild(handBg, -5);

    // 回退按钮
    auto undoText = Label::createWithSystemFont(u8"回退", "Microsoft YaHei", 40);
    auto undoItem = MenuItemLabel::create(undoText, [onUndo](Ref*) {
        if (onUndo)
        {
            onUndo();
        }
    });
    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2(GameConfig::UndoButtonX(size), GameConfig::UndoButtonY()));
    _scene->addChild(menu, 20);
}

Node* GameView::createCardNode(const CardData& data, const Vec2& pos)
{
    Node* node = CardNode::createCardNode(data, pos, GameConfig::kCardWidth, GameConfig::kCardHeight);
    if (node)
    {
        _scene->addChild(node, 5);
    }
    return node;
}

void GameView::setupCardsFromData(const std::vector<CardData>& leftBoard,
                                 const std::vector<CardData>& rightBoard,
                                 const std::vector<CardData>& handCards,
                                 const std::function<void(const CardData&, Node*)>& onBoardCardCreated,
                                 const std::function<void(const CardData&, Node*)>& onHandCardCreated,
                                 const std::function<void(int)>& onCardClicked)
{
    const Size size = Director::getInstance()->getVisibleSize();
    const float handY = GameConfig::HandY();
    const float stackTopY = GameConfig::BoardTopY();
    const float leftX = GameConfig::BoardLeftX(size);
    const float rightX = GameConfig::BoardRightX(size);
    const float overlapY = GameConfig::BoardOverlapY();

    // 左侧牌堆：采用轻微的水平偏移和垂直重叠进行布局
    for (size_t i = 0; i < leftBoard.size(); ++i)
    {
        Vec2 pos = Vec2(leftX + static_cast<float>(i) * GameConfig::kCardWidth / 3.0f,
                       stackTopY + static_cast<float>(i) * overlapY);
        auto node = createCardNode(leftBoard[i], pos);
        if (onBoardCardCreated) onBoardCardCreated(leftBoard[i], node);
        bindCardTouch(node, leftBoard[i].id, onCardClicked);
    }

    // 右侧牌堆
    for (size_t i = 0; i < rightBoard.size(); ++i)
    {
        Vec2 pos = Vec2(rightX - static_cast<float>(i) * GameConfig::kCardWidth / 3.0f,
                       stackTopY + static_cast<float>(i) * overlapY);
        auto node = createCardNode(rightBoard[i], pos);
        if (onBoardCardCreated) onBoardCardCreated(rightBoard[i], node);
        bindCardTouch(node, rightBoard[i].id, onCardClicked);
    }

    // 手牌区：左侧的牌以一定间距排列，最右侧固定放置一张牌
    const float handLeftX = GameConfig::HandLeftX(size);
    const float handRightX = GameConfig::HandRightX(size);
    size_t hcount = handCards.size();

    // 最右侧的牌单独放置，其余牌（如果有）分布在左侧
    float leftSpacing = GameConfig::kCardWidth * 0.8f; // 左侧手牌组的默认间距

    for (size_t i = 0; i < hcount; ++i)
    {
        float x = 0.0f;
        if (i == hcount - 1)
        {
            // 最后一张牌精确放置在 handRightX 位置
            x = handRightX;
        }
        else
        {
            // 其余的牌从 handLeftX 开始依次放置
            x = handLeftX + leftSpacing * static_cast<float>(i);
        }

        Vec2 pos = Vec2(x, handY);
        auto node = createCardNode(handCards[i], pos);
        if (onHandCardCreated) onHandCardCreated(handCards[i], node);
        bindCardTouch(node, handCards[i].id, onCardClicked);
    }
}

void GameView::bindCardTouch(Node* node, int cardId, const std::function<void(int)>& onCardClicked)
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [node](Touch* touch, Event*) {
        Vec2 p = node->convertToNodeSpace(touch->getLocation());
        Rect localRect(-GameConfig::kCardWidth * 0.5f, -GameConfig::kCardHeight * 0.5f, GameConfig::kCardWidth, GameConfig::kCardHeight);
        return localRect.containsPoint(p);
    };

    listener->onTouchEnded = [onCardClicked, cardId](Touch*, Event*) {
        if (onCardClicked)
        {
            onCardClicked(cardId);
        }
    };

    _scene->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, node);
}

void GameView::moveNodeTo(Node* node, const Vec2& pos, float duration, const std::function<void()>& onFinished)
{
    if (!node)
    {
        return;
    }

    node->stopAllActions();
    if (onFinished)
    {
        node->runAction(Sequence::create(
            MoveTo::create(duration, pos),
            CallFunc::create(onFinished),
            nullptr));
    }
    else
    {
        node->runAction(MoveTo::create(duration, pos));
    }
}

void GameView::stopNodeActions(Node* node)
{
    if (node)
    {
        node->stopAllActions();
    }
}

void GameView::setNodeVisible(Node* node, bool visible)
{
    if (node)
    {
        node->setVisible(visible);
    }
}

void GameView::setNodePosition(Node* node, const Vec2& pos)
{
    if (node)
    {
        node->setPosition(pos);
    }
}

Vec2 GameView::getNodePosition(Node* node) const
{
    return node ? node->getPosition() : Vec2::ZERO;
}

void GameView::setNodeZOrder(Node* node, int z)
{
    if (node)
    {
        node->setLocalZOrder(z);
    }
}
