#ifndef __GAMEVIEW_H__
#define __GAMEVIEW_H__

#include "cocos2d.h"
#include "GameModel.h"
#include "GameConfig.h"
#include "CardNode.h"
#include <functional>
#include <vector>

using namespace cocos2d;

class GameView
{
public:
    explicit GameView(Scene* scene);

    // 构建背景与按钮等界面元素
    void setupGameUI(const std::function<void()>& onUndo);

    // 创建并添加卡牌节点到场景
    Node* createCardNode(const CardData& data, const Vec2& pos);

    // 构建并摆放所有卡牌（兼容旧调用）
    void setupCards(const std::function<void(const CardData&, Node*)>& onBoardCardCreated,
                    const std::function<void(const CardData&, Node*)>& onHandCardCreated,
                    const std::function<void(int)>& onCardClicked);

    // 使用外部提供的牌堆数据自动布局卡牌
    void setupCardsFromData(const std::vector<CardData>& leftBoard,
                            const std::vector<CardData>& rightBoard,
                            const std::vector<CardData>& handCards,
                            const std::function<void(const CardData&, Node*)>& onBoardCardCreated,
                            const std::function<void(const CardData&, Node*)>& onHandCardCreated,
                            const std::function<void(int)>& onCardClicked);

    // 为卡牌节点绑定点击回调
    void bindCardTouch(Node* node, int cardId, const std::function<void(int)>& onCardClicked);

    // 节点动画与状态控制
    void moveNodeTo(Node* node, const Vec2& pos, float duration, const std::function<void()>& onFinished = nullptr);
    void stopNodeActions(Node* node);
    void setNodeVisible(Node* node, bool visible);
    void setNodePosition(Node* node, const Vec2& pos);
    Vec2 getNodePosition(Node* node) const;
    void setNodeZOrder(Node* node, int z);

private:
    Scene* _scene;
};

#endif // __GAMEVIEW_H__
