#pragma once
#include "Color.h"
#include <fstream>
#include <string>

class Window
{
	std::ofstream out;
	std::string Format = "P3";
	int MaxRGB = 255;
public:
	Color AmbientColor;
	int Width = 0, Height = 0;
	Window(std::string FileName) : out(FileName), Width(0), Height(0), AmbientColor({ 0,0,0 }), Format("P3"), MaxRGB(255) {};
	Window() = default;
	void OpenFile(std::string FileName);
	void SetFormat(std::string Format);
	void SetMaxRGB(int MaxRGB);
	void InitPPM();
	void OutputColor(Color color);
	void NewLine();
};