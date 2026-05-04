#include "GameController.h"
#include "CardJsonReader.h"
#include "GameView.h"
#include <cstdlib>

using namespace cocos2d;

GameController::GameController(Scene* scene)
{
    _view.reset(new GameView(scene));
}

GameController::~GameController()
{
}

void GameController::init()
{
    _view->setupGameUI([this]() { this->undoLast(); });

    // Load card data from JSON file and pass to view for pure layout
    std::vector<CardData> leftBoard, rightBoard, handCards;
    bool ok = CardJsonReader::LoadFromFile(GameConfig::CardDataFile(), leftBoard, rightBoard, handCards);
    if (!ok || (leftBoard.empty() && rightBoard.empty() && handCards.empty()))
    {
        FILE* f = fopen("error_log.txt", "w");
        if (f) {
            fprintf(f, "Failed to load cards: ok=%d, left=%zu right=%zu hand=%zu\n", ok, leftBoard.size(), rightBoard.size(), handCards.size());
            fclose(f);
        }
        // 如果没有正确读取数据，则直接结束程序，表示程序启动失败
        exit(1);
    }

    // Provide simple binding callbacks: controller receives only the CardData triple and binds nodes
    _view->setupCardsFromData(
        leftBoard,
        rightBoard,
        handCards,
        [this](const CardData& data, Node* node) {
            // controller stores the card record and indexes
            _cards[data.id] = { data, node };
            _nodeToCardId[node] = data.id;
            _boardCards.push_back(data.id);
        },
        [this](const CardData& data, Node* node) {
            _cards[data.id] = { data, node };
            _nodeToCardId[node] = data.id;
            _handCards.push_back(data.id);
        },
        [this](int id) { this->onCardClicked(id); }
    );

    refreshHandZOrder();
}

void GameController::undoLast()
{
    if (_undoStack.empty()) return;
    CardSnapshot snap = _undoStack.top();
    _undoStack.pop();
    applySnapshot(snap, true);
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

        Vec2 activePos = _view->getNodePosition(activeNode);
        Vec2 clickedPos = _view->getNodePosition(clickedNode);

        std::swap(_handCards[activeIndex], _handCards[handIndex]);

        _view->moveNodeTo(clickedNode, activePos, GameConfig::kAnimTime);
        _view->moveNodeTo(activeNode, clickedPos, GameConfig::kAnimTime);

        refreshHandZOrder();
        return;
    }

    // 点击主牌区牌时，尝试与最右侧待匹配牌进行匹配
    if (boardIndex >= 0 && activeIndex >= 0)
    {
        int boardId = _boardCards[boardIndex];
        bool isClickable = true;
        Node* clickedNode = _cards[boardId].node;
        Vec2 clickedPos = _view->getNodePosition(clickedNode);

        for (int otherId : _boardCards)
        {
            if (otherId == boardId) continue;
            Node* otherNode = _cards[otherId].node;
            Vec2 otherPos = _view->getNodePosition(otherNode);

            // 如果有其他的牌覆盖在它上面（Y 坐标更小表示在更下方生成，会压住上面的牌），则不可点击
            if (otherPos.y < clickedPos.y - 1.0f)
            {
                if (std::abs(otherPos.x - clickedPos.x) < GameConfig::kCardWidth &&
                    std::abs(otherPos.y - clickedPos.y) < GameConfig::kCardHeight)
                {
                    isClickable = false;
                    break;
                }
            }
        }

        if (!isClickable) return;

        int activeId = _handCards[activeIndex];

        int activeRank = _cards[activeId].data.rank;
        int boardRank = _cards[boardId].data.rank;

        if (!isMatch(boardRank, activeRank)) return;

        _undoStack.push(captureSnapshot());

        Node* activeNode = _cards[activeId].node;
        Node* boardNode = _cards[boardId].node;
        Vec2 activePos = _view->getNodePosition(activeNode);

        _boardCards.erase(_boardCards.begin() + boardIndex);
        _handCards[activeIndex] = boardId;

        // 桌面牌先移动到手牌位置，动画结束后再隐藏原待匹配牌
        _view->moveNodeTo(boardNode, activePos, GameConfig::kAnimTime, [this, activeNode]() {
            this->_view->setNodeVisible(activeNode, false);
        });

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
            s.positions[pair.first] = _view->getNodePosition(pair.second.node);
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

        auto visIt = snapshot.visibilities.find(pair.first);
        if (visIt != snapshot.visibilities.end())
        {
            _view->setNodeVisible(node, visIt->second);
        }

        _view->stopNodeActions(node);
        if (animated)
            _view->moveNodeTo(node, pair.second, GameConfig::kAnimTime);
        else
            _view->setNodePosition(node, pair.second);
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
    const int handBaseZ = 50;
    for (size_t i = 0; i < _handCards.size(); ++i)
    {
        auto it = _cards.find(_handCards[i]);
        if (it != _cards.end())
        {
            _view->setNodeZOrder(it->second.node, handBaseZ + static_cast<int>(i));
        }
    }

    const int boardBaseZ = 10;
    for (size_t i = 0; i < _boardCards.size(); ++i)
    {
        auto it = _cards.find(_boardCards[i]);
        if (it != _cards.end())
        {
            _view->setNodeZOrder(it->second.node, boardBaseZ + static_cast<int>(i));
        }
    }
}
