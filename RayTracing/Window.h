#pragma once
#include "Color.h"
#include <fstream>
#include <string>
#include "Vectors.h"

class Window
{
	std::ofstream out;
	std::string Format = "P3";
	int MaxRGB = 255;
	Vec2i Dimensions;
public:
	Window(const std::string& FileName) : out(FileName), Dimensions({ 0,0 }), Format("P3"), MaxRGB(255) {};
	Window() = default;
	void OpenFile(const std::string &FileName);
	void SetFormat(const std::string &Format);
	void SetMaxRGB(int MaxRGB);
	bool SetDimensions(const Vec2i &Dimensions);

	Vec2i GetDimensions() const;

	void InitPPM();
	bool OutputColor(const Color &color);
	bool NewLine();

	void CloseFile();
	bool IsFileOpen();
};