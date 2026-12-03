#include <iostream>
#include <string>
#include <vector>
#include <print>
#include <array>

const std::string GDRV_FILE = "name,hardest_place;PlayerA,#5,PlayerB,,;10,15,20;A,,,B,A,B,";

int main() {
  std::vector<std::string> props;
  std::string stack;
  std::vector<std::vector<std::string>> users_info;
  std::vector<std::string> user_info;
  std::vector<std::vector<std::string>> reviews;
  std::vector<std::string> review;
  std::vector<std::string> percents;
  int state = 0;

  const std::array<std::vector<std::string>*, 4> ARRS = {
    &props, &user_info, &percents, &review
  };

  for (const char& ch : GDRV_FILE) {
    if (ch == ',' || ch == ';') {
      std::vector<std::string>& flat_vec = *ARRS.at(state);
      flat_vec.push_back(stack);
      stack = "";

      if (state == 1 || state == 3) {
        std::vector<std::string>* flat;
        std::vector<std::vector<std::string>>* vec;
        size_t size_ref;

        if (state == 1) {
          flat = &user_info;
          vec = &users_info;
          size_ref = props.size();
        } else {
          flat = &review;
          vec = &reviews;
          size_ref = users_info.size();
        }

        if (flat->size() == size_ref) {
          vec->push_back(std::move(*flat));

          flat->clear();
        }
      }

      if (ch == ';') state += 1;

      continue;
    }

    stack += ch;
  }

  std::println("{}", props);
  std::println("{}", users_info);
  std::println("{}", percents);
  std::println("{}", reviews);

  std::cout << GDRV_FILE << '\n';

  return 0;
}
