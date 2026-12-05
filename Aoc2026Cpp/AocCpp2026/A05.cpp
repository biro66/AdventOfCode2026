#include "pch.h"
#include "A05.h"

// A: 144 
// A: 18346 Low
// A: 18881 Low
// A: 25445

Button::Button(string s) : type(Type::NumberA), a(0), b(0)
{
	if (std::isdigit(s[0]))
	{
		if (s.size() == 1)
		{
			type = Type::NumberA;
			a = uint8_t(s[0] - '0');
		}
		else if( s.size()==4 )
		{
			type = Type::ChangeAB;
			a = uint8_t(s[0] - '0');
			assert(s[1] == '-');
			assert(s[2] == '>');
			b = uint8_t(s[3] - '0');
		}
		else
		{
			assert(0);
		}
	}
	else if(s[0]=='*')
	{
		type = Type::MulA;
		a = uint8_t(s[1] - '0');
	}
	else if (s[0] == '/')
	{
		type = Type::DivA;
		a = uint8_t(s[1] - '0');
	}
	else if (s[0] == 'o')
	{
		type = Type::Oct;
	}
	else if (s[0] == 'b')
	{
		type = Type::Bksp;
	}
	else
	{
		assert(0);
	}
}

static int64_t decimalToOctal(int64_t n)
{
	int64_t octal = 0;
	int64_t factor = 1;

	while (n > 0)
	{
		octal += factor * (n % 8);
		factor *= 10;
		n /= 8;
	}

	return octal;
}

static int64_t changeAtoB(int64_t n, uint8_t a, uint8_t b)
{
	int64_t changed = 0;
	int64_t factor = 1;

	if (n == 0 && a == 0) /* Special case: 0->b */
	{
		changed = 5;
	}
	else
	{
		while (n > 0)
		{
			uint8_t c = uint8_t(n % 10u);
			if (c == a)
			{
				c = b;
			}
			changed += factor * c;
			factor *= 10;
			n /= 10;
		}
	}

	return changed;
}

int64_t Button::Do(int64_t value) const
{
	int64_t ret = 0;

	switch (type)
	{
	case Type::NumberA:
		if (value == 0)
			ret = a;
		else
		{
			ret = 10 * value + a;
		}
		break;
	case Type::MulA:
		ret = value * a;
		break;
	case Type::DivA:
		ret = value / a;
		break;
	case Type::ChangeAB:
		ret = changeAtoB(value, a, b);
		break;
	case Type::Oct:
		ret = decimalToOctal(value);
		break;
	case Type::Bksp:
		ret = value / 10;
		break;
	default:
		assert(0);
	}
	if (ret >= 10000)
	{
		ret = value;
	}
	return ret;
}

vector<Button> Button::ToVector(string s)
{
	vector<string> vsb = SplitString(s, " ");
	vector<Button> buttons;

	for (string sb : vsb)
	{
		sb.erase(sb.begin(), sb.begin() + 1);
		sb.erase(sb.end() - 1, sb.end());
		Button button(sb);

		buttons.push_back(button);
	}

	return buttons;
}

int64_t Button::Calc(vector<Button>& v)
{
	int64_t ret = 0;

	for (const Button& b : v)
	{
		ret = b.Do(ret);
	}
	return ret;
}

int64_t Button::Calc(int64_t value, const Button &b)
{
	int64_t ret = 0;

	ret = b.Do(value);

	return ret;
}

A05::A05(AlgoType at, vector<string>& lines) : algoType(at), nSum(0)
{
	for (string& s : lines)
	{
		buttons = Button::ToVector(s);
	}
}

void A05::DisplayIt(void)
{
}

void A05::Calc(void)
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
static void add1(const vector<Button>& buttons, set<int64_t>& s)
{
	size_t n = buttons.size();

	for (size_t i1 = 0; i1 < n; ++i1)
	{
		vector<Button> vB;

		vB.push_back(buttons[i1]);

		int64_t a = Button::Calc(vB);
		s.insert(a);
	}
}

static void add2(const vector<Button>& buttons, set<int64_t>& s)
{
	size_t n = buttons.size();

	for (size_t i1 = 0; i1 < n; ++i1)
	{
		for (size_t i2 = 0; i2 < n; ++i2)
		{
			vector<Button> vB;

			vB.push_back(buttons[i1]);
			vB.push_back(buttons[i2]);

			int64_t a = Button::Calc(vB);
			s.insert(a);
		}
	}
}

static void add3(const vector<Button>& buttons, set<int64_t> &s)
{
	size_t n = buttons.size();

	for (size_t i1 = 0; i1 < n; ++i1)
	{
		for (size_t i2 = 0; i2 < n; ++i2)
		{
			for (size_t i3 = 0; i3 < n; ++i3)
			{
				vector<Button> vB;

				vB.push_back(buttons[i1]);
				vB.push_back(buttons[i2]);
				vB.push_back(buttons[i3]);

				int64_t a = Button::Calc(vB);
				s.insert(a);
			}
		}
	}
}

void A05::CalcA(void)
{
	set<int64_t> s;

	add1(buttons, s);
	add2(buttons, s);
	add3(buttons, s);

	for (const int64_t& b : s)
	{
		nSum += b;
	}
}

void A05::CalcB(void)
{
	set<int64_t> s;
    size_t before = s.size();

	for(const Button &b : buttons)
	{
		int64_t a = Button::Calc(0, b);
		s.insert(a);
	}

	while (before!=s.size())
	{
		before = s.size();

		for (const int64_t aN : s)
		{
			for (const Button& button : buttons)
			{
			int64_t a = Button::Calc(aN, button);
			s.insert(a);
			}
		}
	}

	for (const int64_t& b : s)
	{
		nSum += b;
	}
}

int64_t A05::Get(void)
{
    return nSum;
}
