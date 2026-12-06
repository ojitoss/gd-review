#include <iostream>
#include <string>
#include <vector>
#include <print>
#include <array>
#include <format>
#include <ranges>

using namespace std;

const string GDRV_FILE = "name,hardest_place;PlayerA,#5,PlayerB,,;10,15,20;A,,,B,A,B,";

string split_with_comma(ranges::input_range auto&& arr, bool skip_when_comma = false) {
  string res;

  for (const string str : arr) {
    if (skip_when_comma) {
      if (str == "") {
        res += ',';
        continue;
      }
    }
    if (!res.empty()) res += ',';
    res += (str == "") ? "," : str;
  }

  return res;
}

struct GDRV_Content {
  vector<string> props;
  vector<vector<string>> users_info;
  vector<vector<string>> reviews;
  vector<string> percents;

  static GDRV_Content deserializate(string file_content) {
    GDRV_Content res;

    string stack;
    vector<string> user_info;
    vector<string> review;
    int state = 0;

    const array<vector<string>*, 4> ARRS = {
      &res.props, &user_info, &res.percents, &review
    };

    for (const char& ch : file_content) {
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
            vec = &res.users_info;
            size_ref = res.props.size();
          } else {
            flat = &review;
            vec = &res.reviews;
            size_ref = res.users_info.size();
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

    return res;
  }

  string serializate() {
  return format("{};{};{};{},",
        split_with_comma(this->props),
        split_with_comma(this->users_info | views::join),
        split_with_comma(this->percents),
        split_with_comma(this->reviews | views::join, true)
    );
  }
};

int main() {
  GDRV_Content file = GDRV_Content::deserializate(GDRV_FILE);

  println("{}", file.props);
  println("{}", file.users_info);
  println("{}", file.percents);
  println("{}", file.reviews);

  cout << GDRV_FILE << '\n';
  cout << file.serializate() << '\n';
  cout << (file.serializate() == GDRV_FILE) << '\n';

  return 0;
}
