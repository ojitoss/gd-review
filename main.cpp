#include <iostream>
#include <string>
#include <vector>
#include <print>

const std::string GDRV_FILE = "name,hardest_place;PlayerA,#5,PlayerB,,;10,15,20;A,,,B,A,B,";

int main() {
  std::vector<std::string> props;
  std::string stack;
  std::vector<std::vector<std::string>> users_info;
  std::vector<std::string> user_info;
  std::vector<std::vector<std::string>> reviews;
  std::vector<std::string> review;
  std::vector<int> percents;
  int state = 0;

  for (const char& ch : GDRV_FILE) {
    if (state == 0) {
      if (ch == ',' || ch == ';') {
        props.push_back(stack);
        stack = "";

        if (ch == ';')  state = 1;

        continue;
      }

      stack += ch;
    }

    if (state == 1) {
      if (ch == ',' || ch == ';') {
        user_info.push_back(stack);
        stack = "";

        if (user_info.size() == props.size()) {
          users_info.push_back(std::move(user_info));

          user_info.clear();
        }

        if (ch == ';') state = 2;

        continue;
      }

      stack += ch;
    }

    if (state == 2) {
      if (ch == ',' || ch == ';') {
        percents.push_back(std::stoi(stack));
        stack = "";

        if (ch == ';') state = 3;

        continue;
      }

      stack += ch;
    }

    if (state == 3) {
      if (ch == ',') {
        review.push_back(stack);
        stack = "";

        if (review.size() == users_info.size()) {
          reviews.push_back(std::move(review));

          review.clear();
        }

        continue;
      }

      stack += ch;
    }
  }

  std::println("{}", props);
  std::println("{}", users_info);
  std::println("{}", percents);
  std::println("{}", reviews);

  std::cout << GDRV_FILE << '\n';

  return 0;
}
