#include <iostream>
#include <string>
#include <sys/ioctl.h>
#include <unistd.h>

// draw chars
// Box drawing characters
namespace BoxChars
{
    const std::string TOP_LEFT = "┌";
    const std::string TOP_RIGHT = "┐";
    const std::string BOTTOM_LEFT = "└";
    const std::string BOTTOM_RIGHT = "┘";
    const std::string HORIZONTAL = "─";
    const std::string VERTICAL = "│";
    const std::string TEE_DOWN = "┬";
    const std::string TEE_UP = "┴";
    const std::string TEE_RIGHT = "├";
    const std::string TEE_LEFT = "┤";
}

// move cursor to spicific position
void gotoxy(int x, int y)
{
    std::cout << "\033[" << y << ";" << x << "H" << std::flush;
}

// draw corner

void drawCorner(int x, int y, std::string corner)
{
    gotoxy(x, y);
    std::cout << corner;
}

// get terminal size
bool getTerminalSize(int &width, int &height)
{
    struct winsize w;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1)
    {
        std::cerr << "Error: Could not get terminal information" << std::endl;
        return false;
    }

    width = w.ws_col;
    height = w.ws_row;

    // Check minimum terminal size
    if (width < 30 || height < 20)
    {
        std::cerr << "Error: Terminal too small. Minimum size: 30x20" << std::endl;
        return false;
    }

    return true;
}

// draw horizontal lines
void drawHorizintalLines(int x, int y, int size)
{
    gotoxy(x, y);
    for (int i = 0; i < size; ++i)
        std::cout << BoxChars::HORIZONTAL;
    std::cout << std::flush;
}

// draw vertiacal lines
void drawVerticalLines(int x, int y, int size)
{
    gotoxy(x, y);
    for (int i = 0; i < size; ++i)
    {
        std::cout << BoxChars::VERTICAL;
        gotoxy(x, y + i + 1);
    }

    std::cout << std::flush;
}

// draw quadrilateral
void drawQuadrilateral(int x, int y, int width, int height)
{
    // draw top length
    drawCorner(x, y, BoxChars::TOP_LEFT);
    drawHorizintalLines(x + 1, y, width - 1);
    drawCorner(x + width, y, BoxChars::TOP_RIGHT);

    // draw left width
    drawVerticalLines(x, y + 1, height);

    // draw right width
    drawVerticalLines(x + width, y + 1, height);

    // draw bottom length
    drawCorner(x, y + height, BoxChars::BOTTOM_LEFT);
    drawHorizintalLines(x + 1, y + height, width - 1);
    drawCorner(x + width, y + height, BoxChars::BOTTOM_RIGHT);
}

int main()
{

    int width, height;

    getTerminalSize(width, height);

    int startWidht = (width / 2) - 10;

    drawQuadrilateral(startWidht, 5, 30, 50);
    std::cout << std::endl;

    return 0;
}