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
};


