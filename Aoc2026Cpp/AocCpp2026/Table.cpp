// Table.c

#include "pch.h"
#include "Table.h"

void TableChar_t::Display(void) const
{
    ::Display(Get());
}

TableChar_t TableChar_t::DrawDirection(const vector<RelPath>& vRP, Pos_t posStart) const
{
    TableChar_t tableNew;
    Pos_t p = posStart;

    tableNew.Set(Get());
    for (const RelPath& rp : vRP)
    {
        for (int i = 0; i < rp.n; ++i)
        {
            [[maybe_unused]] char& ch = tableNew.Get(p);

            assert(ch == '.');
            ch = rp.dir.GetDirCh();
            p = p + rp.dir;
        }
    }
    for (vector<char>& v : tableNew.Get())
    {
        for (char& ch : v)
        {
            if (ch == '#')
                ch = ',';
        }
    }
    return tableNew;
}

TableChar_t TableChar_t::DrawAll(const vector<vector<RelPath>>& vvRP, Pos_t posStart, char chDraw) const
{
    TableChar_t tableNew;

    tableNew.Set(Get());
    for (const vector<RelPath>& vRP : vvRP)
    {
        Pos_t p = posStart;

        for (const RelPath& rp : vRP)
        {
            for (int i = 0; i < rp.n; ++i)
            {
                char& ch = tableNew.Get(p);
                p = p + rp.dir;
                ch = chDraw;
            }
        }
    }
    for (vector<char>& v : tableNew.Get())
    {
        for (char& ch : v)
        {
            if (ch == '#')
                ch = ',';
        }
    }
    return tableNew;
}

size_t TableChar_t::Count(char chCount) const
{
    size_t s = 0;
    for (const vector<char>& v : Get())
    {
        for (const char ch : v)
        {
            if( ch==chCount )
            {
                ++s;
            }
        }
    }
    return s;
}

void TableLabirint_t::AddFrame(void)
{
    vector<vector<char>> vv = Get();
    vector<char> v(NC()+2, '#');

    for (vector<char> &row : vv)
    {
        row.insert(row.begin(), '#');
        row.push_back('#');
    }
    vv.insert(vv.begin(), v);
    vv.push_back(v);
    Set(vv);
}

#define GO_ON_BIGGER 5

vector<RelPath> TableLabirint_t::Walk(Pos_t posStart, Pos_t dir, Pos_t posEnd_)
{
    Reset(posEnd_, false);

    vector<RelPath> relPath;
    relPath = { dir };
    relPath.back().n = 0;
    StepR(posStart, dir, stepScore, 1, relPath, GO_ON_BIGGER);

    relPath = { dir.rotateCW() };
    relPath.back().n = 0;
    StepR(posStart, dir.rotateCW(), stepScore+rotateScore, 1, relPath, GO_ON_BIGGER);

    relPath = { dir.rotateCCW() };
    relPath.back().n = 0;
    StepR(posStart, dir.rotateCCW(), stepScore + rotateScore, 1, relPath, GO_ON_BIGGER);

    return bestRelPath;
}

vector<vector<RelPath>> TableLabirint_t::WalkAll(Pos_t posStart_, Pos_t dir, Pos_t posEnd_)
{
    Reset(posEnd_, true);

    vector<RelPath> relPath;
    try
    {
    relPath = { dir };
    relPath.back().n = 0;
    StepR(posStart_, dir, stepScore, 1, relPath, GO_ON_BIGGER);

    relPath = { dir.rotateCW() };
    relPath.back().n = 0;
    StepR(posStart_, dir.rotateCW(), stepScore + rotateScore, 1, relPath, GO_ON_BIGGER);

    relPath = { dir.rotateCCW() };
    relPath.back().n = 0;
    StepR(posStart_, dir.rotateCCW(), stepScore + rotateScore, 1, relPath, GO_ON_BIGGER);
    }
    catch (...)
    {
        cout << "CATCH" << endl;
    }
    return allBestRelPath;
}

size_t TableLabirint_t::GetScore(Pos_t pos) const
{
    assert((size_t)pos.r < score.NR());
    assert((size_t)pos.c < score.NC());
    return score.Get(pos);
}

void TableLabirint_t::Reset(Pos_t posEnd_, bool findAll_)
{
    nDepthMax = 0;
    posEnd = posEnd_;
    score.Fill(0, 0, NR(), NC());
    bestRelPath.clear();
    allBestRelPath.clear();
    findAll = findAll_;
}

void TableLabirint_t::StepR(Pos_t p, Pos_t d, size_t scr, size_t nDepth, vector<RelPath> relPath, size_t goOnBigger)
{
    bool rec = true;

    //if (p.r == 3 && p.c == 21)
    //{
    //    cout << endl;
    //}

    p = p + d;
    if (nDepthMax < nDepth)
    {
        nDepthMax = nDepth;
    }
    if (Get(p) == '#')
    {
        return;
    }

    if (relPath.back().dir == d)
    {
        relPath.back().n++;
    }
    else
    {
        relPath.push_back({ d });
    }

    bool onlyDir = true;
    while (onlyDir)
    {
        if (score.Get(p) == 0)
        {
            score.Get(p) = scr;
            if (posEnd == p)
            {
                relPath.back().n++;
                bestRelPath = relPath;
                allBestRelPath.push_back(bestRelPath);
                rec = false;
            }
            goOnBigger = GO_ON_BIGGER;
        }
        else if (findAll && score.Get(p) == scr)
        {
            if (posEnd == p)
            {
                relPath.back().n++;
                bestRelPath = relPath;
                allBestRelPath.push_back(bestRelPath);
                rec = false;
            }
        }
        else if (score.Get(p) > scr)
        {
            score.Get(p) = scr;
            if (posEnd == p)
            {
                relPath.back().n++;
                bestRelPath = relPath;
                allBestRelPath.clear();
                allBestRelPath.push_back(bestRelPath);
                rec = false;
            }
        }
        else
        {
            if (goOnBigger > 1)
            {
                goOnBigger--;
            }
            else
            {
                rec = false;
            }
        }
        if (posEnd == p)
        {
            rec = false;
        }
        if (nDepth == 5)
        {
            //rec = false;
        }
        if (rec)
        {
            // one way is possible: stright
            if (Get(p + d) != '#' && Get(p + d.rotateCW()) == '#' && Get(p + d.rotateCCW()) == '#')
            {
                p = p + d;
                ++scr;
                relPath.back().n++;
            }
            else
            {
                onlyDir = false;
            }
        }
        else
        {
            onlyDir = false;
        }
    }
    if (rec)
    {
        StepR(p, d, scr + stepScore, nDepth + 1, relPath, goOnBigger);
        StepR(p, d.rotateCW(), scr + stepScore + rotateScore, nDepth + 1, relPath, goOnBigger);
        StepR(p, d.rotateCCW(), scr + stepScore + rotateScore, nDepth + 1, relPath, goOnBigger);
    }
    else
    {
        /*
        if (relPath.size() >= 2)
        {
            RelPath rp0({-1, 0}, 2);
            RelPath rp1({ 0, 1}, 2);
            if (relPath[0] == rp0 && relPath[1] == rp1)
            {
                cout << endl;
            }
        }
        */
    }
}

template class Table_t<size_t>;
