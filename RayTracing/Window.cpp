#include "Window.h"
#include <algorithm>

void Window::OpenFile(const std::string &FileName)
{
	if (out.is_open()) {
		out.close();
	}
	out.open(FileName);
}
void Window::SetFormat(const std::string &Format)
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
	out << Dimensions.x << ' ' << Dimensions.y<< '\n';
	out << MaxRGB << '\n';
}
bool Window::OutputColor(const Color &color)
{
	if (!out.is_open()) {
		return false;
	}
	out << (int)(std::clamp(color.r, 0.f, 1.f) * 255) << ' '
		<< (int)(std::clamp(color.g, 0.f, 1.f) * 255) << ' '
		<< (int)(std::clamp(color.b, 0.f, 1.f) * 255) << "    ";
	return true;
}

bool Window::NewLine()
{
	if (!out.is_open()) {
		return false;
	}
	out << '\n';
	return true;
}

bool Window::SetDimensions(const Vec2i &Dimensions)
{
	if (out.is_open()) {
		return false;
	}
	this->Dimensions = Dimensions;
	return true;
}

Vec2i Window::GetDimensions() const
{
	return Dimensions;
}

void Window::CloseFile()
{
	if (out.is_open()) {
		out.close();
	}
}

bool Window::IsFileOpen()
{
	return out.is_open();
}


