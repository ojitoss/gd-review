#include <iostream>
#include <string>
#include <vector>
#include <print>

const std::string GDRV_FILE = "name,hardest_place;PlayerA,#5,PlayerB,,;10[\"A\",,]15[,\"B\"]20[\"A\",\"B\"]";

int main() {
  std::vector<std::string> props;
  std::string stack;

  for (const char& ch : GDRV_FILE) {
    if (ch == ',' || ch == ';') {
      props.push_back(stack);
      stack = "";

      if (ch == ',') continue;
      if (ch == ';') break;
    }

    stack += ch;
  }

  std::println("{}", props);

  return 0;
}
