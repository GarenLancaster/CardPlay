#ifndef __GAMEMODEL_H__
#define __GAMEMODEL_H__

#include "cocos2d.h"
#include <map>
#include <vector>

using namespace cocos2d;

// 纯数据结构定义
struct CardData {
    int id;    // 唯一ID
    int rank;  // 1..13
    char suit;  // 'C','D','H','S'
};

struct CardRecord {
    CardData data;
    Node* node;
};

struct CardSnapshot {
    std::vector<int> handOrder;
    std::vector<int> boardOrder;
    std::map<int, Vec2> positions;    // cardId -> 位置
    std::map<int, bool> visibilities;  // cardId -> 可见性
};

#endif // __GAMEMODEL_H__
