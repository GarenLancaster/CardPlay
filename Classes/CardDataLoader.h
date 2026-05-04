#ifndef __CARDDATALOADER_H__
#define __CARDDATALOADER_H__

#include "Classes/GameModel.h"
#include <string>
#include <vector>

class CardDataLoader
{
public:
    static bool LoadFromFile(const std::string& filename,
                             std::vector<CardData>& outLeftBoard,
                             std::vector<CardData>& outRightBoard,
                             std::vector<CardData>& outHand);
};

#endif // __CARDDATALOADER_H__
