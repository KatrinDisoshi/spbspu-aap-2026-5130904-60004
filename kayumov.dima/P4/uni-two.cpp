#include "uni-two.hpp"

char* kayumov::mergeInterleaved(char* const dest, const char* src1, const char* src2, const size_t dest_size) noexcept
{
  if ((dest == nullptr) || (src1 == nullptr) || (src2 == nullptr) || (dest_size == 0))
  {
    return nullptr;
  }

  size_t i = 0;
  size_t j = 0;
  size_t k = 0;

  while (((src1[i] != '\0') || (src2[j] != '\0')) && (k < (dest_size - 1)))
  {
    if (src1[i] != '\0')
    {
      dest[k++] = src1[i++];
    }

    if ((src2[j] != '\0') && (k < (dest_size - 1)))
    {
      dest[k++] = src2[j++];
    }
  }

  dest[k] = '\0';
  return dest;
}
