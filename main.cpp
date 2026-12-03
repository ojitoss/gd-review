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

      switch (state) {
        case 1:
          if (user_info.size() == props.size()) {
            users_info.push_back(std::move(user_info));

            user_info.clear();
          }
          break;
        case 3:
          if (review.size() == users_info.size()) {
            reviews.push_back(std::move(review));
            
            review.clear();
          }
          break;
        default: break;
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
