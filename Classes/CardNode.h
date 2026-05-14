#ifndef __CARDNODE_H__
#define __CARDNODE_H__

#include "cocos2d.h"
#include "GameModel.h"
#include "GameConfig.h"

using namespace cocos2d;

class CardNode
{
public:
    // ���ݿ������ݴ������ӻ��ڵ㣨�� res Ŀ¼����ͼƬ��
    static Node* createCardNode(const CardData& data, const Vec2& pos, float cardWidth, float cardHeight);
};

#endif // __CARDNODE_H__
