#include <stdio.h>
#include <iostream>
#include <array>
#include <print>

int main() {

  FILE* fp;
  int lineLength = 100;
  char line[lineLength];
  fp = popen("evtest /dev/input/event3", "r");

  const int num_finders = 3;
  while(fgets( line, sizeof line, fp) != NULL) {
    fflush(fp);
    // find each of these to confirm we care about this line
    std::array<std::string, num_finders> finders = {"type 1", "EV_KEY", "value 1"};

    int idx = 0;
    int finder_idx = 0;
    int finder_char_idx = 0;
    int found = 0;
    while (line[idx] != '\0') {
      if (finder_char_idx == (finders[finder_idx].length())) {
        finder_char_idx = 0;
        finder_idx++;
        found++;
        if (found == 3) {
          break;
        }
      }
      if (line[idx] == finders[finder_idx][finder_char_idx]) {
        finder_char_idx++;
      }
      idx++;
    }

    if (found == 3) {
      printf("%s", line);
    }

  }
}
