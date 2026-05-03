#include "GameController.h"
#include "CardNode.h"

using namespace cocos2d;

namespace {
    // 依据 1080x2080 设计分辨率微调后的卡牌尺寸与布局参数
    const float kCardWidth = 140.0f;
    const float kCardHeight = 220.0f; // 稍微高一点，更接近截图
    const float kAnimTime = 0.22f;
    const float kMainAreaHeight = 1500.0f;
    const float kPileAreaHeight = 580.0f;
}

GameController::GameController(Scene* scene)
: _scene(scene), _cardWidth(kCardWidth), _cardHeight(kCardHeight)
{
}

GameController::~GameController()
{
}

void GameController::init()
{
    setupGameUI();
    setupCards();
    refreshHandZOrder();
}

void GameController::undoLast()
{
    if (_undoStack.empty()) return;
    CardSnapshot snap = _undoStack.top();
    _undoStack.pop();
    applySnapshot(snap, true);
}

void GameController::setupGameUI()
{
    const Size size = Director::getInstance()->getVisibleSize();

    // 外围灰色边框，尽量贴近截图
    auto overallBg = LayerColor::create(Color4B(138,138,138,255));
    _scene->addChild(overallBg, -10);

    // 主牌区棕色背景
    auto boardBg = LayerColor::create(Color4B(181,122,63,255), size.width, kMainAreaHeight);
    boardBg->setPosition(Vec2(0, kPileAreaHeight));
    _scene->addChild(boardBg, -5);

    // 下方堆牌区紫色背景
    auto handBg = LayerColor::create(Color4B(149,30,141,255), size.width, kPileAreaHeight);
    handBg->setPosition(Vec2::ZERO);
    _scene->addChild(handBg, -5);

    // 仅保留回退按钮
    auto undoText = Label::createWithSystemFont(u8"回退", "Microsoft YaHei", 28);
    auto undoItem = MenuItemLabel::create(undoText, [this](Ref*){ this->undoLast(); });
    auto menu = Menu::create(undoItem, nullptr);
    // 回退按钮放在右侧紫色区域内
    menu->setPosition(Vec2(size.width - 120.0f, kPileAreaHeight * 0.5f));
    _scene->addChild(menu, 20);
}

void GameController::setupCards()
{
    const Size size = Director::getInstance()->getVisibleSize();
    const float handY = kPileAreaHeight * 0.5f;
    const float stackTopY = kPileAreaHeight + kMainAreaHeight - 260.0f; // 牌堆的起始纵坐标

    // 左侧牌堆中心点和右侧牌堆中心点
    const float leftX = size.width * 0.28f;
    const float rightX = size.width * 0.72f;
    const float overlapY = -kCardHeight *4/5.0f; // 卡牌叠放时的竖向偏移

    // 左侧牌堆：从后到前为 K、3、3、3（最前面）
    CardData left_back = { 11, 13, 'C' };
    CardData left_mid = { 12, 3, 'C' };
    CardData left_front = { 13, 3, 'D' }; // 红心 3 在最前面

    std::vector<CardData> lefts = { left_back, left_mid, left_front };
    for (size_t i = 0; i < lefts.size(); ++i)
    {
        Vec2 pos = Vec2(leftX+i* kCardWidth/3, stackTopY + i * overlapY);
        auto node = createCardNode(lefts[i], pos);
        _cards[lefts[i].id] = { lefts[i], node };
        _nodeToCardId[node] = lefts[i].id;
        // 按照顺序将牌添加到桌面
        _boardCards.push_back(lefts[i].id);
        bindCardTouch(node, lefts[i].id);
    }

    // 右侧牌堆：从后到前为 3、3、2
    CardData right_back = { 21, 3, 'C' };
    CardData right_mid = { 22, 3, 'C' };
    CardData right_front = { 23, 2, 'S' };

    std::vector<CardData> rights = { right_back, right_mid, right_front };
    for (size_t i = 0; i < rights.size(); ++i)
    {
        Vec2 pos = Vec2(rightX - i * kCardWidth / 3, stackTopY + i * overlapY);
        auto node = createCardNode(rights[i], pos);
        _cards[rights[i].id] = { rights[i], node };
        _nodeToCardId[node] = rights[i].id;
        _boardCards.push_back(rights[i].id);
        bindCardTouch(node, rights[i].id);
    }

    // 底部手牌区：左侧两张重叠，右侧一张单独显示
    const float handLeftX = size.width * 0.35f;
    const float handRightX = size.width * 0.65f;

    CardData hand_left_lower = { 31, 3, 'C' };
    CardData hand_left_top = { 32, 1, 'H' }; // 红心 A
    CardData hand_right = { 33, 4, 'C' };

    // 左边两张牌略微错位叠放
    auto nodeLower = createCardNode(hand_left_lower, Vec2(handLeftX, handY));
    auto nodeTop = createCardNode(hand_left_top, Vec2(handLeftX + kCardWidth*2/3.0f, handY));
    auto nodeRight = createCardNode(hand_right, Vec2(handRightX, handY));

    _cards[hand_left_lower.id] = { hand_left_lower, nodeLower };
    _cards[hand_left_top.id] = { hand_left_top, nodeTop };
    _cards[hand_right.id] = { hand_right, nodeRight };

    _nodeToCardId[nodeLower] = hand_left_lower.id;
    _nodeToCardId[nodeTop] = hand_left_top.id;
    _nodeToCardId[nodeRight] = hand_right.id;

    // 手牌顺序：左下、左上、右侧待匹配牌（最后一个）
    _handCards.push_back(hand_left_lower.id);
    _handCards.push_back(hand_left_top.id);
    _handCards.push_back(hand_right.id);

    bindCardTouch(nodeLower, hand_left_lower.id);
    bindCardTouch(nodeTop, hand_left_top.id);
    bindCardTouch(nodeRight, hand_right.id);
}

Node* GameController::createCardNode(const CardData& data, const Vec2& pos)
{
    Node* node = CardNode::createCardNode(data, pos, _cardWidth, _cardHeight);
    if (node)
    {
        _scene->addChild(node, 5);
    }
    return node;
}

void GameController::bindCardTouch(Node* node, int cardId)
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [node](Touch* touch, Event*) {
        Vec2 p = node->convertToNodeSpace(touch->getLocation());
        Rect localRect(-kCardWidth * 0.5f, -kCardHeight * 0.5f, kCardWidth, kCardHeight);
        return localRect.containsPoint(p);
    };

    listener->onTouchEnded = [this, cardId](Touch*, Event*) {
        onCardClicked(cardId);
    };

    _scene->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, node);
}

void GameController::onCardClicked(int cardId)
{
    int handIndex = getHandIndex(cardId);
    int boardIndex = getBoardIndex(cardId);

    // 待匹配牌为手牌区最右侧那张
    int activeIndex = _handCards.empty() ? -1 : (int)_handCards.size() - 1;

    // 点击手牌区其他牌时，和最右侧待匹配牌交换
    if (handIndex >= 0 && handIndex != activeIndex)
    {
        _undoStack.push(captureSnapshot());
        int activeId = _handCards[activeIndex];
        int clickedId = _handCards[handIndex];

        Node* activeNode = _cards[activeId].node;
        Node* clickedNode = _cards[clickedId].node;

        Vec2 activePos = activeNode->getPosition();
        Vec2 clickedPos = clickedNode->getPosition();

        std::swap(_handCards[activeIndex], _handCards[handIndex]);

        clickedNode->stopAllActions();
        activeNode->stopAllActions();
        clickedNode->runAction(MoveTo::create(kAnimTime, activePos));
        activeNode->runAction(MoveTo::create(kAnimTime, clickedPos));

        refreshHandZOrder();
        return;
    }

    // 点击主牌区牌时，尝试与最右侧待匹配牌进行匹配
    if (boardIndex >= 0 && activeIndex >= 0)
    {
        int activeId = _handCards[activeIndex];
        int boardId = _boardCards[boardIndex];

        int activeRank = _cards[activeId].data.rank;
        int boardRank = _cards[boardId].data.rank;

        if (!isMatch(boardRank, activeRank)) return;

        _undoStack.push(captureSnapshot());

        Node* activeNode = _cards[activeId].node;
        Node* boardNode = _cards[boardId].node;

        Vec2 activePos = activeNode->getPosition();


        // 桌面牌替换掉原来的待匹配牌，成为新的手牌
        _boardCards.erase(_boardCards.begin() + boardIndex);
        _handCards[activeIndex] = boardId;

        // 桌面牌先移动到手牌位置，动画结束后再隐藏原待匹配牌
        boardNode->stopAllActions();
        boardNode->runAction(Sequence::create(
            MoveTo::create(kAnimTime, activePos),
            CallFunc::create([activeNode]() {
                activeNode->setVisible(false);
            }),
            nullptr));

        refreshHandZOrder();
    }
}

CardSnapshot GameController::captureSnapshot() const
{
    CardSnapshot s;
    s.handOrder = _handCards;
    s.boardOrder = _boardCards;
    for (const auto& pair : _cards)
    {
        if (pair.second.node)
        {
            s.positions[pair.first] = pair.second.node->getPosition();
            s.visibilities[pair.first] = pair.second.node->isVisible();
        }
    }
    return s;
}

void GameController::applySnapshot(const CardSnapshot& snapshot, bool animated)
{
    _handCards = snapshot.handOrder;
    _boardCards = snapshot.boardOrder;

    for (const auto& pair : snapshot.positions)
    {
        auto it = _cards.find(pair.first);
        if (it == _cards.end()) continue;
        Node* node = it->second.node;

        // 恢复可见性
        auto visIt = snapshot.visibilities.find(pair.first);
        if (visIt != snapshot.visibilities.end())
        {
            node->setVisible(visIt->second);
        }

        // 恢复位置
        node->stopAllActions();
        if (animated)
            node->runAction(MoveTo::create(kAnimTime, pair.second));
        else
            node->setPosition(pair.second);
    }
    refreshHandZOrder();
}

bool GameController::isMatch(int a, int b) const
{
    return std::abs(a - b) == 1;
}

int GameController::getHandIndex(int cardId) const
{
    for (size_t i = 0; i < _handCards.size(); ++i)
        if (_handCards[i] == cardId) return (int)i;
    return -1;
}

int GameController::getBoardIndex(int cardId) const
{
    for (size_t i = 0; i < _boardCards.size(); ++i)
        if (_boardCards[i] == cardId) return (int)i;
    return -1;
}

void GameController::refreshHandZOrder()
{
    // 右侧待匹配牌显示在最上层
    const int handBaseZ = 50;
    for (size_t i = 0; i < _handCards.size(); ++i)
    {
        auto it = _cards.find(_handCards[i]);
        if (it != _cards.end())
        {
            it->second.node->setLocalZOrder(handBaseZ + static_cast<int>(i));
        }
    }

    const int boardBaseZ = 10;
    for (size_t i = 0; i < _boardCards.size(); ++i)
    {
        auto it = _cards.find(_boardCards[i]);
        if (it != _cards.end())
        {
            it->second.node->setLocalZOrder(boardBaseZ + static_cast<int>(i));
        }
    }
}
