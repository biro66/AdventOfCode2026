#pragma once

class RelPath
{
public:
    Pos_t    dir;
    uint16_t n;

    RelPath(Pos_t d)
    {
        dir = d;
        n = 1;
    }
    RelPath(Pos_t d, uint16_t n1)
    {
        dir = d;
        n = n1;
    }
    bool operator==(const RelPath& rp) const
    {
        return dir == rp.dir && n == rp.n;
    }

    static uint64_t Length(const vector<RelPath>& vRP)
    {
        uint64_t ret = 0;

        for (const RelPath& rp : vRP)
        {
            ret += rp.n;
        }
        if (vRP.size() > 0)
        {
            ret--;
        }
        return ret;
    }

};


