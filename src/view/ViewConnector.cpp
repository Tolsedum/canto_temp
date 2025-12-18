#include "ViewConnector.hpp"

void view::View::assign(nlohmann::json&& value){
    std::map<std::string, nlohmann::json> m{value};
    parser_.assign(m);
}

void view::View::assign(std::string&& key, nlohmann::json&& value){
    parser_.assign(key, value);
}

void view::View::render(){
    parser_.render();
}

void view::View::initParser(
    std::string& output,
    ContentSettings& contentSettings
){
    parser_.initParser(output, contentSettings);
}
// g++ -std=c++20 -Wall -Wextra  -o output/libview.so src/view/ViewConnector.o src/canto_temp/Parser.o src/canto_temp/parser_logic/Extends.o src/canto_temp/parser_logic/Tag.o src/canto_temp/parser_logic/Token.o src/canto_temp/parser_logic/tools.o src/canto_temp/parser_logic/Variables.o