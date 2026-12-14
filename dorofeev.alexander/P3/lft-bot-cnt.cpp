#include "lft-bot-cnt.hpp"

namespace dorofeev {

  void lftBotCnt(int *m, int rows, int cols)
  {
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;
    int step = 1;
    while (top <= bottom && left <= right) {
      for (int j = left; j <= right; ++j) {
        m[bottom * cols + j] += step;
        ++step;
      }
      --bottom;

      for (int i = bottom; i >= top; --i) {
        m[i * cols + right] += step;
        ++step;
      }
      --right;

      if (top <= bottom) {
        for (int j = right; j >= left; --j) {
          m[top * cols + j] += step;
          ++step;
        }
        ++top;
      }

      if (left <= right) {
        for (int i = top; i <= bottom; ++i) {
          m[i * cols + left] += step;
          ++step;
        }
        ++left;
      }
    }
  }

}
