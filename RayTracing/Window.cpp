#include "Window.h"
#include <algorithm>

void Window::OpenFile(std::string FileName)
{
	if (out.is_open()) {
		out.close();
	}
	out.open(FileName);
}
void Window::SetFormat(std::string Format)
{
	this->Format = Format;
}
void Window::SetMaxRGB(int MaxRGB)
{
	this->MaxRGB = MaxRGB;
}
void Window::InitPPM()
{
	out << Format << '\n';
	out << Width << ' ' << Height << '\n';
	out << MaxRGB << '\n';
}
void Window::OutputColor(Color color)
{
	out << (int)(std::clamp(color.r, 0.f, 1.f) * 255) << ' '
		<< (int)(std::clamp(color.g, 0.f, 1.f) * 255) << ' '
		<< (int)(std::clamp(color.b, 0.f, 1.f) * 255) << "    ";
}

void Window::NewLine()
{
	out << '\n';
}


