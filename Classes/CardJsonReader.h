#ifndef __CARDJSONREADER_H__
#define __CARDJSONREADER_H__

#include "GameModel.h"
#include <string>
#include <vector>

namespace CardJsonReader
{
    // Loads JSON formats like the workspace cardData.json (keys: "boardCrad", "handCard")
    // Fills left/right/hand vectors. Returns true on success.
    bool LoadFromFile(const std::string& filename,
                      std::vector<CardData>& outLeftBoard,
                      std::vector<CardData>& outRightBoard,
                      std::vector<CardData>& outHand);
}

#endif // __CARDJSONREADER_H__
