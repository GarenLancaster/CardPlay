#include "CardJsonReader.h"
#include "cocos2d.h"
#include <cctype>
#include <cstdlib>
#include <string>
#include <vector>

using namespace cocos2d;

namespace {
    static char SuitFromString(const std::string& s)
    {
        if (s.empty()) return 'C';
        char c = s[0];
        if (c == 'C' || c == 'D' || c == 'H' || c == 'S') return c;
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        if (c == 'C' || c == 'D' || c == 'H' || c == 'S') return c;
        return 'C';
    }

    static void SkipSpaces(const std::string& text, size_t& pos)
    {
        while (pos < text.size() && std::isspace(static_cast<unsigned char>(text[pos])))
        {
            ++pos;
        }
    }

    static size_t FindMatchingBracket(const std::string& text, size_t openPos)
    {
        int depth = 0;
        bool inString = false;
        for (size_t i = openPos; i < text.size(); ++i)
        {
            char c = text[i];
            if (inString)
            {
                if (c == '\\' && i + 1 < text.size())
                {
                    ++i;
                }
                else if (c == '"')
                {
                    inString = false;
                }
                continue;
            }

            if (c == '"')
            {
                inString = true;
            }
            else if (c == '[')
            {
                ++depth;
            }
            else if (c == ']')
            {
                --depth;
                if (depth == 0)
                {
                    return i;
                }
            }
        }
        return std::string::npos;
    }

    static bool ParseToken(const std::string& text, size_t& pos, std::string& out)
    {
        SkipSpaces(text, pos);
        out.clear();
        if (pos >= text.size()) return false;

        if (text[pos] == '"')
        {
            ++pos;
            while (pos < text.size())
            {
                char c = text[pos++];
                if (c == '\\' && pos < text.size())
                {
                    out.push_back(text[pos++]);
                }
                else if (c == '"')
                {
                    return true;
                }
                else
                {
                    out.push_back(c);
                }
            }
            return false;
        }

        size_t start = pos;
        while (pos < text.size())
        {
            char c = text[pos];
            if (c == ',' || c == ']' || std::isspace(static_cast<unsigned char>(c)))
            {
                break;
            }
            ++pos;
        }
        out.assign(text, start, pos - start);
        return !out.empty();
    }

    static bool ParseCardPair(const std::string& text, size_t pairStart, size_t pairEnd, CardData& outCard, int& idSeed)
    {
        size_t pos = pairStart;
        std::string rankText;
        std::string suitText;

        if (!ParseToken(text, pos, rankText)) return false;
        SkipSpaces(text, pos);
        if (pos < pairEnd && text[pos] == ',') ++pos;
        if (!ParseToken(text, pos, suitText)) return false;

        outCard.id = idSeed++;
        outCard.rank = std::atoi(rankText.c_str());
        outCard.suit = SuitFromString(suitText);
        return true;
    }

    static bool ParseCardArray(const std::string& text, size_t arrayPos, std::vector<CardData>& outVec, int& idSeed)
    {
        if (arrayPos == std::string::npos || arrayPos >= text.size() || text[arrayPos] != '[')
        {
            return false;
        }

        size_t endPos = FindMatchingBracket(text, arrayPos);
        if (endPos == std::string::npos)
        {
            return false;
        }

        size_t pos = arrayPos + 1;
        while (pos < endPos)
        {
            SkipSpaces(text, pos);
            if (pos >= endPos) break;
            if (text[pos] == ',')
            {
                ++pos;
                continue;
            }
            if (text[pos] != '[')
            {
                ++pos;
                continue;
            }

            size_t pairStart = pos + 1;
            size_t pairEnd = FindMatchingBracket(text, pos);
            if (pairEnd == std::string::npos || pairEnd > endPos)
            {
                return false;
            }

            CardData cd{};
            if (ParseCardPair(text, pairStart, pairEnd, cd, idSeed))
            {
                outVec.push_back(cd);
            }

            pos = pairEnd + 1;
        }

        return true;
    }

    static size_t FindKeyArrayStart(const std::string& text, const char* key)
    {
        size_t keyPos = text.find(key);
        if (keyPos == std::string::npos)
        {
            return std::string::npos;
        }

        size_t bracketPos = text.find('[', keyPos);
        if (bracketPos == std::string::npos)
        {
            return std::string::npos;
        }

        return bracketPos;
    }
}

bool CardJsonReader::LoadFromFile(const std::string& filename,
                                  std::vector<CardData>& outLeftBoard,
                                  std::vector<CardData>& outRightBoard,
                                  std::vector<CardData>& outHand)
{
    outLeftBoard.clear();
    outRightBoard.clear();
    outHand.clear();

    std::string fullPath = FileUtils::getInstance()->fullPathForFilename(filename);
    if (fullPath.empty()) return false;

    std::string content = FileUtils::getInstance()->getStringFromFile(fullPath);
    if (content.empty()) return false;

    int idSeed = 1;

    std::vector<CardData> boardCards;
    size_t boardPos = FindKeyArrayStart(content, "boardCard");
    if (boardPos != std::string::npos)
    {
        ParseCardArray(content, boardPos, boardCards, idSeed);
    }

    if (!boardCards.empty())
    {
        const size_t half = boardCards.size() / 2;
        outLeftBoard.assign(boardCards.begin(), boardCards.begin() + half);
        outRightBoard.assign(boardCards.begin() + half, boardCards.end());
    }

    size_t handPos = FindKeyArrayStart(content, "handCard");
    if (handPos != std::string::npos)
    {
        ParseCardArray(content, handPos, outHand, idSeed);
    }

    return !(outLeftBoard.empty() && outRightBoard.empty() && outHand.empty());
}
