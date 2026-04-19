#pragma once
struct Color
{
public:
	int R;
	int G;
	int B;
public:
	COLORREF GetColorRef()
	{
		return RGB(R, G, B);
	}
public:
	Color operator + (const Color& _otherC)
	{
		return Color(R + _otherC.R, G + _otherC.G, B + _otherC.B);
	}
	Color operator + (const int& _otherF)
	{
		return Color(R + _otherF, G + _otherF, B + _otherF);
	}
	Color operator - (const Color& _otherC)
	{
		return Color(R - _otherC.R, G - _otherC.G, B - _otherC.B);
	}
	Color operator - (const int& _otherF)
	{
		return Color(R - _otherF, G - _otherF, B - _otherF);
	}
	Color operator * (const int& _otherF)
	{
		return Color(
			min(R * _otherF, 255),
			min(G * _otherF, 255),
			min(B * _otherF, 255));
	}
};
