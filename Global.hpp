#include<iostream>
#include<vector>
#include<string>

using std::cout;
using std::vector;
using std::string;

void display_options_horizontal(vector<string> options = {}, vector<string> non_standard_characters = {});
void display_options_vertical(vector<string> options = {}, vector<string> non_standard_characters = {});

template<size_t options_length, size_t non_standard_characters_length>
void display_options_horizontal(const string (&options)[options_length], const string (&non_standard_characters)[non_standard_characters_length]);

template<size_t options_length, size_t non_standard_characters_length>
void display_options_vertical(const string (&options)[options_length], const string (&non_standard_characters)[non_standard_characters_length]);