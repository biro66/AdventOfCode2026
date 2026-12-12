#pragma once

class Instruction
{
public:
    int64_t value;
    bool isMinusAcc;
    bool isCondition;
    bool isLarger;
    int64_t conditonValue;

    Instruction() {};
    Instruction(string str) : value(0), isMinusAcc(false), isCondition(false), conditonValue(0)
    {
        vector<string> vS = SplitString(str, " ");
        assert(vS.size() > 4);
        assert(vS[0].compare("acc") == 0);
        assert(vS[1].compare("=") == 0);
        bool bMinus = (vS[3].compare("-") == 0);

        if (vS[2].compare("acc") == 0)
        {
            value = (int64_t)std::stoll(vS[4]);
            if (bMinus)
            {
                value = -value;
            }
        }
        else
        {
            value = (int64_t)std::stoll(vS[2]);
            isMinusAcc = bMinus;
        }
        if (vS.size() > 5)
        {
            assert(vS[5].compare("if") == 0);
            assert(vS[6].compare("acc") == 0);
            isCondition = true;
            if (vS[7].compare("<") == 0)
            {
                isLarger = false;
            }
            else
            {
                assert(vS[7].compare(">") == 0);
                isLarger = true;
            }
            conditonValue = (int64_t)std::stoll(vS[8]);
        }
    }

    static int64_t Calculate(const vector<Instruction> instructions, int64_t acc)
    {
		for (const Instruction& inst : instructions)
		{
			if (inst.isCondition)
			{
				if (inst.isLarger)
				{
					if (acc <= inst.conditonValue)
					{
						continue;
					}
				}
				else
				{
					if (acc >= inst.conditonValue)
					{
						continue;
					}
				}
			}
			if (inst.isMinusAcc)
			{
				acc = inst.value - acc;
			}
			else
			{
				acc = inst.value + acc;
			}
		}
        return acc;
    }
};

class A11
{
public:
    enum class AlgoType : unsigned short { A, B };

private:
    AlgoType algoType;

    vector<Instruction> instructions;
    int64_t nSum = 0;

public:
    A11(AlgoType at, vector<string>& lines_);
    void DisplayIt(void);
    void Calc(void);
    int64_t Get(void);

private:
    void CalcA(void);
    void CalcB(void);
};

