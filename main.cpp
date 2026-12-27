#include <chrono>
#include <cmath>
#include <iostream>
#include <numbers>
#include <sys/ioctl.h>
#include <thread>
#include <unistd.h>
#include <vector>

using namespace std;

constexpr double PI = numbers::pi;

typedef struct {
  int red;
  int green;
  int blue;
} colour_t;

vector<vector<float>> update_board(const double height, const double width,
                                   const double da, const int arms) {
  vector<vector<float>> board(height, vector<float>(width, -1.0f));
  double x_org = width / 2;
  double y_org = height / 2;
  for (double r = 1; r <= width; r += 0.5) {
    for (int arm = 0; arm < arms; arm++) {
      double angle = da - r / 2 + arm * PI;
      double x_cord = round(x_org + r * cos(angle));
      double y_cord = round(y_org + 0.5 * r * sin(angle));
      if (x_cord >= 0 && x_cord < width && y_cord >= 0 && y_cord < height) {
        board[y_cord][x_cord] = r / (width / 2);
      }
    }
  }
  return board;
}

void colour(const float t) {
  static const vector<colour_t> colors{{255, 245, 220},
                                       {255, 200, 110},
                                       {235, 110, 160},
                                       {150, 90, 220},
                                       {60, 110, 230}};
  int n = colors.size() - 1;
  float s = clamp(t, 0.0f, 1.0f) * n;
  int i = s >= n ? n - 1 : (int)s;
  float f = s - i;
  cout << "\x1b[38;2;"
       << (int)(colors[i].red + f * (colors[i + 1].red - colors[i].red)) << ';'
       << (int)(colors[i].green + f * (colors[i + 1].green - colors[i].green))
       << ';'
       << (int)(colors[i].blue + f * (colors[i + 1].blue - colors[i].blue))
       << 'm';
}

void draw_board(const vector<vector<float>> &board) {
  cout << "\x1b[?2026h\x1b[H";
  for (const auto &row : board) {
    for (float col : row) {
      if (col < 0) {
        cout << ' ';
      } else {
        colour(col);
        cout << (col < 0.12f ? '.' : col < 0.3f ? '*' : '#');
      }
    }
    cout << "\x1b[0m\n";
  }
  cout << "\x1b[?2026l";
  cout.flush();
}

int main(void) {
  winsize ws;
  double width = 202;
  double height = 101;
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
    width = ws.ws_col;
    height = ws.ws_row - 1;
  }
  double da = 0;
  const int arms = 2;
  while (true) {
    vector<vector<float>> board = update_board(height, width, da, arms);
    draw_board(board);
    da += 0.20;
    this_thread::sleep_for(chrono::milliseconds(66));
  }
}
