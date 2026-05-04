#ifndef __GAMECONTROLLER_H__
#define __GAMECONTROLLER_H__

#include "cocos2d.h"
#include "GameModel.h"
#include "GameConfig.h"
#include "GameView.h"
#include <unordered_map>
#include <stack>
#include <memory>

using namespace cocos2d;

class GameController
{
public:
    GameController(Scene* scene);
    ~GameController();

    // 初始化游戏
    void init();

    // 回退上一步
    void undoLast();

private:
    // 游戏逻辑
    void onCardClicked(int cardId);

    CardSnapshot captureSnapshot() const;
    void applySnapshot(const CardSnapshot& snapshot, bool animated);

    bool isMatch(int a, int b) const;
    int getHandIndex(int cardId) const;
    int getBoardIndex(int cardId) const;
    void refreshHandZOrder();

private:
    std::unique_ptr<GameView> _view;

    std::map<int, CardRecord> _cards; // 卡牌ID -> 记录
    std::unordered_map<Node*, int> _nodeToCardId;

    std::vector<int> _handCards; // 顺序，index 0 是底部，最后一个是待匹配牌
    std::vector<int> _boardCards;

    std::stack<CardSnapshot> _undoStack;
};

#endif // __GAMECONTROLLER_H__
