#include "pch.h"
#include "A06.h"

#include "Matrix.h"

// 

A06::A06(AlgoType at, vector<string>& lines_) : algoType(at), nSum(0)
{
    for (string& s : lines_)
    {
        vector<string> vS1 = SplitString(s, "-");
		assert(vS1.size() == 2);

        int32_t a = (int32_t)std::stoi(vS1[0]);

        vector<string> vS2 = SplitString(vS1[1], ",");
		assert(vS1.size() > 0);

        for (const string& s2 : vS2)
        {
            int32_t b = (int32_t)std::stoi(s2);
            connections.insert({a, b});
            connections.insert({b, a});
        }
    }
}

void A06::DisplayIt(void)
{
}

void A06::Calc(void)
{
    if (algoType == AlgoType::A)
    {
        CalcA();
    }
    else
    {
        CalcB();
    }
}

// Solves the all-pairs shortest path problem using Floyd Warshall algorithm
void floydWarshall(Matrix<A06::DistanceType> &dist, size_t V)
{
    size_t i, j, k;

    /* Add all vertices one by one to
      the set of intermediate vertices.
      ---> Before start of an iteration, we
      have shortest distances between all
      pairs of vertices such that the shortest
      distances consider only the
      vertices in set {0, 1, 2, .. k-1} as
      intermediate vertices.
      ----> After the end of an iteration,
      vertex no. k is added to the set of
      intermediate vertices and the set
      becomes {0, 1, 2, .. k} */
    size_t dk = V>100 ? V / 100 : 1;
    for (k = 0; k < V; k++) {
		if (k % dk == 0) 
            std::cout << '.';
        // Pick all vertices as source one by one
        for (i = 0; i < V; i++) {
            // Pick all vertices as destination for the
            // above picked source
            for (j = 0; j < V; j++) {
                // If vertex k is on the shortest path from
                // i to j, then update the value of
                // dist[i][j]
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }
    std::cout << '\n';
}

void saveVector(const vector<size_t>& v, const char *fname)
{
    string  strFN = GetResultsFN(fname);

    std::ofstream ofs(strFN);
    for (const size_t& val : v)
    {
        ofs << val << '\n';
    }
}

vector<size_t> loadVector(const char* fname)
{
    string  strFN = GetResultsFN(fname);
    vector<size_t> v;
    size_t a;

    std::ifstream ifs(strFN);
    while(ifs >> a)
    {
		v.push_back(a);
    }
    return v;
}

//template<class  T> void saveMatrix(const Matrix<T> &mat, const char* fname)
void saveMatrix(const Matrix<A06::DistanceType> &mat, const char* fname)
{
    string strFN = GetResultsFN(fname);
    size_t nr = mat.row();
    size_t nc = mat.col();

    std::ofstream ofs(strFN);
    ofs << nr << " " << nc << endl;
    for (size_t r = 0; r < nr; ++r)
    {
        for (size_t c = 0; c < nc; ++c)
        {
            ofs << mat[r][c] << " ";
        }
        ofs << '\n';
    }
}

Matrix<A06::DistanceType> loadMatrix(const char* fname)
{
    string  strFN = GetResultsFN(fname);
    size_t nr = 0;
    size_t nc = 0;

    std::ifstream ifs(strFN);
    ifs >> nr >> nc;

    Matrix<A06::DistanceType> *mat = new     Matrix<A06::DistanceType>(nr, nc);

    for (size_t r = 0; r < nr; ++r)
    {
        for (size_t c = 0; c < nc; ++c)
        {
            ifs >> (*mat)[r][c];
        }
    }
    return *mat;
}

static vector<int32_t> getIds(const multimap<int32_t, int32_t> &connections, size_t nConnection)
{
    vector<int32_t> vIds;
    int32_t countId = -1;
    size_t count = 0;

    for(const pair<int32_t, int32_t> &p:connections)
    {
        int32_t id = p.first;
        if (countId == id)
        {
            ++count;
        }
        else
        {
            if (count == nConnection)
            {
				vIds.push_back(countId);
            }
            countId = id;
            count = 1;
        }
        // Implementation for getting corners
    }
    if (count == nConnection)
    {
        vIds.push_back(countId);
    }
    return vIds;
}

static vector<int32_t> getNext(const multimap<int32_t, int32_t>& connections, const int32_t id, const vector<int32_t> vSides)
{
    multimap<int32_t, int32_t>::const_iterator it = connections.find(id);
    vector<int32_t> vNext;

    for (; it != connections.end() && it->first == id; ++it)
    {
        const int32_t idNext = it->second;
        if (find(vSides.begin(), vSides.end(), idNext) != vSides.end())
        {
            vNext.push_back(idNext);
        }
    }
    return vNext;
}

static void removeOriginalSides(vector<int32_t> &vNext, const vector<int32_t>& vSidesAll)
{
    for(vector<int32_t>::iterator it = vNext.begin(); it!=vNext.end(); )
    {
        if (find(vSidesAll.begin(), vSidesAll.end(), *it) != vSidesAll.end())
        {
            it = vNext.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

static void removeFromConnectionsIf(multimap<int32_t, int32_t>& connectionsTemporary, int32_t id, int32_t idIfNext)
{
    multimap<int32_t, int32_t>::const_iterator it = connectionsTemporary.find(id);
    vector<int32_t> vRemoved;

    for (; it != connectionsTemporary.end() && it->first == id;)
    {
        const int32_t idNext = it->second;
        if (idNext == idIfNext) 
        {
            vRemoved.push_back(idNext);
            it = connectionsTemporary.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

static void removeFromConnections1(multimap<int32_t, int32_t>& connectionsTemporary, int32_t id)
{
    multimap<int32_t, int32_t>::const_iterator it = connectionsTemporary.find(id);
    vector<int32_t> vRemoved;

    for (; it != connectionsTemporary.end() && it->first == id;)
    {
        const int32_t idNext = it->second;
        vRemoved.push_back(idNext);
        it = connectionsTemporary.erase(it);
    }

    for (int32_t idRemove : vRemoved)
    {
        removeFromConnectionsIf(connectionsTemporary, idRemove, id);
    }
}

static void removeFromConnections(multimap<int32_t, int32_t>& connectionsTemporary, vector<A06::DistanceType> vIds)
{
    for (A06::DistanceType idRemove : vIds)
    {
        removeFromConnections1(connectionsTemporary, (int32_t)idRemove);
    }
}

void A06::CalcA(void)
{
    vector<size_t> vId, vIdR;

    vIdR.insert(vIdR.end(), (size_t)(connections.rbegin()->first) + 1, 0);
    vIdR[(size_t)(connections.begin()->first)] = 0;
    vId.push_back((size_t)(connections.begin()->first));

    for(const pair< int32_t, int32_t> &p: connections)
    {
        size_t id = (size_t)p.first;

        if (vId.back() != id)
        {
            vIdR[id] = vId.size();
            vId.push_back(id);
        }
    }

    size_t maxId = vId.size();
    Matrix<DistanceType> distance(maxId, maxId);

    for(size_t r=0; r<maxId; ++r)
    {
        for(size_t c=0; c<maxId; ++c)
        {
            distance[r][c] = (r==c) ? 0 : maxDistance;
        }
    }

    for (const pair<int64_t, int64_t>& p : connections)
    {
		distance[vIdR[(size_t)p.first]][vIdR[(size_t)p.second]] = 1;
    }

    //distance.printToStdOut();

    floydWarshall(distance, maxId);

    //distance.printToStdOut();

    int64_t idMin = -1;
    size_t distMin= maxDistance;
    size_t dist = 0;

    for (size_t r = 1; r < maxId; ++r)
    {
        dist = 0;
        for (size_t c = 1; c < maxId; ++c)
        {
            if (distance[r][c] > dist)
            {
                dist = distance[r][c];
            }
        }
        if (dist < distMin)
        {
            distMin = dist;
            idMin = (int64_t)r;
        }
    }

    nSum = (int64_t)vId[(size_t)idMin];

    saveVector(vId, "vId.txt");
    saveVector(vIdR, "vIdR.txt");
    saveMatrix(distance, "distance.txt");
}

void A06::CalcB(void)
{
    vector<size_t> vId, vIdR;

    vId = loadVector("vId.txt");
    vIdR = loadVector("vIdR.txt");
    Matrix<DistanceType> distance = loadMatrix("distance.txt");

    std::cout << std::format("Matrix loaded\n");

    size_t m = (size_t)sqrt(distance.col());
    size_t n = m;
    size_t ir = 0u;
    int32_t nextCornerId = 0;
    connectionsTemporary = connections;
    vSidesAll.clear();
    Matrix<DistanceType> map(m, n);

    vector<DistanceType> vTop = getTopRow(n, m, nextCornerId);
    map.setRow(vTop, ir);
    while (n > 1)
    {
        std::cout << std::format("CalcB={}\n", n);

        removeFromConnections(connectionsTemporary, vTop);
        --n;
        ++ir;
        vTop = getTopRow(n, m, nextCornerId);
        map.setRow(vTop, ir);
    }

    Pos_t pos = getPos(map);

    std::cout << std::format("ResultB {},{}\n", pos.r, pos.c);

    saveMatrix(map, "map.txt");
}

int64_t A06::Get(void)
{
    return nSum;
}

//---------------------------------------------------------

vector<A06::DistanceType> A06::getTopRow(const size_t n, const size_t m, int32_t& nextCornerId)
{
    vector<DistanceType> vTop;
    vector<int32_t> vCorners = getIds(connectionsTemporary, n>1u ? 2u : 1u);
    vector<int32_t> vSides = getIds(connectionsTemporary, n > 1u ? 3u : 2u);
    bool bRemoveOriginalSides = false;

    if (vSidesAll.empty())
    {
        vSidesAll = vSides;
    }
    else
    {
        if (n > 1)
        {
            removeOriginalSides(vSides, vSidesAll);
            bRemoveOriginalSides = true;
        }
    }

    assert(m % 2 == 1);
    const size_t sizeCorners = (n > 1) ? 4 : 2;
    assert(vCorners.size() == sizeCorners);
    const size_t sizeSides = (m == n) ? (2 * (n - 2) + 2 * (m - 2)) : m - 2;
    assert(vSides.size() == sizeSides);

    vector<int32_t>::iterator itCorner = find(vCorners.begin(), vCorners.end(), nextCornerId);
    if (itCorner == vCorners.end())
    {
        itCorner = vCorners.begin();
    }

    vTop.push_back((A06::DistanceType)*itCorner);
    vector<int32_t> vNext = getNext(connectionsTemporary, (int32_t)vTop.back(), vSides);
    assert(vNext.size() == 1 || vNext.size() == 2);
    if (vNext.size() == 2)
    {
        nextCornerId = vNext.back();
    }
    else if (vNext.size() == 1)
    {
        vector<int32_t> vNextCorner = getNext(connectionsTemporary, (int32_t)vTop.back(), vCorners);
        assert(vNext.size() == 1 || n==1);
        if (!vNextCorner.empty())
        {
            nextCornerId = vNextCorner.front();
        }
    }

    vTop.push_back((A06::DistanceType)vNext.front());
    std::cout << std::format("+");
    while ((vNext = getNext(connectionsTemporary, (int32_t)vTop.back(), vSides)), vNext.size() >= 1)
    {
        assert(vNext.size() == 1 || vNext.size() == 2);

        if (vNext.size() == 2)
        {
            assert(vTop.size() > 2);
            if (vTop[vTop.size() - 2] == (A06::DistanceType)vNext.front())
            {
                vNext.erase(vNext.begin());
            }
            else if (vTop[vTop.size() - 2] == (A06::DistanceType)vNext.back())
            {
                vNext.pop_back();
            }
            else
            {
                std::cout << std::format("?");
            }
            assert(vNext.size() == 1);
        }
        else if (vNext.size() == 1)
        {
            if (vTop[vTop.size() - 2] == (A06::DistanceType)vNext.back())
            {
                vNext.pop_back();
                break;
            }
        }

        if (bRemoveOriginalSides)
        {
            removeOriginalSides(vNext, vSidesAll);
        }

        vTop.push_back((A06::DistanceType)vNext.front());
        size_t sizeTmp = vTop.size();
        std::cout << std::format(".");
        assert(vTop.size() <= m);
    }
    vector<int32_t> vCornersExcept(vCorners);
    vector<int32_t>::iterator itCornersExcept = find(vCornersExcept.begin(), vCornersExcept.end(), (int32_t)vTop.front());

    if (itCornersExcept != vCornersExcept.end())
    {
        vCornersExcept.erase(itCornersExcept);
    }

    vNext = getNext(connectionsTemporary, (int32_t)vTop.back(), vCornersExcept);
    assert(vNext.size() == 1); /* corner is the only possibility */
    vTop.push_back((A06::DistanceType)vNext.front());
    std::cout << std::format("+");

    return vTop;
}

//---------------------------------------------------------

static Pos_t findPos(const Matrix<A06::DistanceType>& map, int32_t id)
{
    for (size_t r = 0; r < map.row(); ++r)
    {
        for (size_t c = 0; c < map.col(); ++c)
        {
            if (map[r][c] == (A06::DistanceType)id)
            {
                return Pos_t(r, c);
            }
        }
    }
    return Pos_t(0, 0);
}

static void translate(vector<Pos_t>& vPosFound, const Pos_t delta)
{
    for (Pos_t& p: vPosFound)
    {
        p.r += delta.r;
        p.c += delta.c;
    }
}
static void rotate(vector<Pos_t>& vPosFound)
{
    for (Pos_t& p : vPosFound)
    {
        int32_t tmp = p.r;
        p.r = p.c;
        p.c = -tmp;
    }
}

static bool calcError(const vector<Pos_t>& vPosFound, const vector<Pos_t>& vPos)
{
    vector<Pos_t> vTmp;
    Pos_t diff = (vPosFound[0] - vPos[0]);
    int32_t err = 0;

    for (size_t i = 0; i < 3; ++i)
    {
        Pos_t p = vPosFound[i] - vPos[i];
        vTmp.push_back(p);
		err += (diff!=p);
    }
    return err;
}

Pos_t A06::getPos(const Matrix<A06::DistanceType>& map)
{
    Pos_t ret(0, 0);
    vector<Pos_t> vPos, vPosFound;
    int32_t idFind = 0;
    size_t size = map.col();

    if (size == 3)
    {
        vPos.push_back(Pos_t(11, 20));
        vPos.push_back(Pos_t(10, 22));
        vPos.push_back(Pos_t(12, 20));
        idFind = 7;
    }
    else
    {
        vPos.push_back(Pos_t(47, 30));
        vPos.push_back(Pos_t(29, 59));
        vPos.push_back(Pos_t(56, 35));
        idFind = 2026;
    }
    vPosFound.clear();
    vPosFound.push_back(findPos(map, 1));
    vPosFound.push_back(findPos(map, 2));
    vPosFound.push_back(findPos(map, 3));
    vPosFound.push_back(findPos(map, idFind));

    translate(vPosFound, Pos_t(-vPosFound[0].r, -vPosFound[0].c));
    int32_t err = calcError(vPosFound, vPos);
    
	while (err > 0)
	{
        std::cout << std::format("err={}\n", err);
        if (err > 0)
		{
			rotate(vPosFound);
		}
        err = calcError(vPosFound, vPos);
	}

    translate(vPosFound, vPos[0]);

    ret = vPosFound.back();

    return ret;
}
