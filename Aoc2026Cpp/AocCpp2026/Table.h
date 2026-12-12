#pragma once

#include "RelPath.h"

template <class T>
class Table_t : private vector<vector<T> >
{
public:
    size_t NC(void) const { return this->empty() ? 0 : this->front().size(); }
    size_t NR(void) const { return this->size(); }

    void Fill(T chIn, T chFrame, size_t nR, size_t nC)
    {
        vector<T> chLine;
        chLine.insert(chLine.end(), nC, chIn);
        chLine.front() = chFrame;
        chLine.back() = chFrame;
        this->clear();
        this->insert(this->end(), nR, chLine);
        replace(this->front().begin(), this->front().end(), chIn, chFrame);
        replace(this->back().begin(), this->back().end(), chIn, chFrame);
    }

    T& Get(const Pos_t& p) { return this->at((size_t)p.r)[(size_t)p.c]; }
    const T& Get(const Pos_t& p) const { return this->at((size_t)p.r)[(size_t)p.c]; }

    vector<vector<T> >& Get(void) { return *(vector<vector<T>>*)this; }
    const vector<vector<T> >& Get(void) const { return *(vector<vector<T>>*)this; }
    void Set(const vector<vector<T>>& v) { *(vector<vector<T>>*)this = v; }
};


class TableChar_t : public Table_t<char>
{
public:
    void Display(void) const;
    TableChar_t DrawDirection(const vector<RelPath>& vRP, Pos_t posStart) const;
    TableChar_t DrawAll(const vector<vector<RelPath>>& vvRP, Pos_t posStart, char chDraw) const;
    size_t Count(char chCount) const;

private:
};

class TableLabirint_t : public TableChar_t
{
    size_t stepScore = 1;
    size_t rotateScore = 0;

    size_t nDepthMax = 0;
    Pos_t posEnd;
    Table_t<size_t> score;
    vector<RelPath> bestRelPath;
    vector<vector<RelPath>> allBestRelPath;
    bool findAll = false;

public:
    void SetWalkParam(size_t stepScore_, size_t rotateScore_) {
        stepScore = stepScore_;
        rotateScore = rotateScore_;
    }
    size_t nRotate = 0;

    void AddFrame(void);

    vector<RelPath> Walk(Pos_t posStart, Pos_t dir, Pos_t posEnd);
    vector<vector<RelPath>> WalkAll(Pos_t posStart, Pos_t dir, Pos_t posEnd);
    size_t GetScore(Pos_t posStart) const;
    size_t GetMaxDepth(void) const { return nDepthMax; }
private:
    void Reset(Pos_t posEnd, bool findAll);
    void StepR(Pos_t p, Pos_t d, size_t score, size_t nDepth, vector<RelPath> relPath, size_t goOnBigger);
};
