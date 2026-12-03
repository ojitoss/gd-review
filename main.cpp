#include <iostream>
#include <string>
#include <vector>
#include <print>
#include <array>

using namespace std;

const string GDRV_FILE = "name,hardest_place;PlayerA,#5,PlayerB,,;10,15,20;A,,,B,A,B,";

int main() {
  vector<string> props;
  string stack;
  vector<vector<string>> users_info;
  vector<string> user_info;
  vector<vector<string>> reviews;
  vector<string> review;
  vector<string> percents;
  int state = 0;

  const array<vector<string>*, 4> ARRS = {
    &props, &user_info, &percents, &review
  };

  for (const char& ch : GDRV_FILE) {
    if (ch == ',' || ch == ';') {
      vector<string>& flat_vec = *ARRS.at(state);
      flat_vec.push_back(stack);
      stack = "";

      if (state == 1 || state == 3) {
        vector<string>* flat;
        vector<vector<std::string>>* vec;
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

  println("{}", props);
  println("{}", users_info);
  println("{}", percents);
  println("{}", reviews);

  cout << GDRV_FILE << '\n';

  return 0;
}
