#include <iostream>

// #include "canto_temp/Parser.hpp"

#include "../tests/test_variables.cpp"

void testVar(){
    
   // std::vector<std::map<std::string, nlohmann::json>> xs;
   // xs.push_back({
   //     { "enable", false },
   //     { "url", "http://example.com" },
   //     { "value", "Example" },
   // });
   // xs.push_back({
   //     { "enable", false },
   //     { "url", "undefined" },
   //     { "value", std::vector<int>{1,2,3,4,5,6,7,8,9} },
   // });
   // xs.push_back({
   //     { "enable", true },
   //     { "url", "http://google.com" },
   //     { "value", "Google" },
   // });
   std::map<std::string, nlohmann::json> list_vars;
   list_vars["title"] = "Sample Site";
   // list_vars["column"] = std::vector<std::map<std::string, std::string>>{
   //     {{"fruit", "apple"}},
   //     {{"fruit", "orange"}},
   //     {{"fruit", "red"}},
   //     {{"fruit", "red"}}
   // };
   list_vars["column"] = std::vector<std::string>{
       "fruit", "apple", "red"
   };
   list_vars["column2"] = std::vector<int>{
       1, 3, 2
   };
   list_vars["replace"] = std::map<std::string, std::string>{
       {"%this%", "fruit"},
       {"%that%", "oranges"}
   };
   // list_vars["xs"] = xs;
   // std::map<std::string, nlohmann::json> par;
   // par["comments"] = "string";
   // par["comments1"] = "d";
   // list_vars["content"] = par;
   // list_vars["count"] = 1;
   ContentReader container;
   ContentSettings contentSettings;

   contentSettings.setContent
       ("{{ 42.55|round }}");
   container.contentInit(
       std::forward<ContentSettings>(contentSettings)
   );
   std::string output{};
   canto_temp::Parser parser(
       std::move(output), 
       std::move(contentSettings)
   );
   parser.assign(list_vars);
   parser.render();
   output.append(1, '\n');
   std::cout << output << std::endl;
}

void parserMony(){
     std::string file_name{"mony.html"};
     if(std::filesystem::exists(file_name)){
         std::ifstream file_p{file_name};
         // file_p.open(file_name.begin(), std::ios::binary);
         std::map<std::string, 
             std::vector<std::string>> mony{};
         int iter = 0;
      
         std::string code, ru, en;
         for (std::string line; std::getline(file_p, line); ){
             canto_temp::parser_logic::trim(line);
             if(line.find("<td>") != std::string::npos){
                 line = line.substr(4);
                 line.erase(line.size()-5);
                 if(iter == 1){
                     code = line;
                 }else if(iter == 3){
                     ru = line;
                 }else if(iter == 4){
                     en = line;
                     mony[code] = {en, ru};
                     // set_data = false;
                 }
                 iter++;
             }else if(line == "</tr>"){
                 iter = 0;
             }
         }
         std::ofstream ru_file("currency/ru/currency_name.len", std::ios::trunc);
         std::ofstream en_file("currency/en/currency_name.len", std::ios::trunc);
         for (auto &&i : mony){
             std::cout << i.first ;
             for (auto &&iter : i.second){
                 std::cout << " " <<  iter;
             }
             std::cout << std::endl;
             std::string write{"code: \""};
             write.append(i.first).append("\"\n");
             en_file << write << "len: " << "\""<< i.second[0] <<"\"\n\n";
             ru_file << write << "len: " << "\""<< i.second[1] <<"\"\n\n";
            
        }
        ru_file.close();
        en_file.close();
    }else{
        std::cout<< "not exist: " << file_name << std::endl;
    }
}

// void parserLang(){
//     std::string file_name{"ht.html"};
//     if(std::filesystem::exists(file_name)){
//         std::ifstream file_p{file_name};
//         // file_p.open(file_name.begin(), std::ios::binary);
//         bool next_data = false;
//         bool set_data = false;
//         std::map<std::string, 
//             std::vector<std::string>> contry{};
//         int iter = 0;
        
//         std::string pre_line, code, ru, en;
//         for (std::string line; std::getline(file_p, line); ){
//             canto_temp::parser_logic::ltrim(line);
//             canto_temp::parser_logic::rtrim(line);
//             if(line == "<tr>"){
//                 set_data = true;
//             }else if(line == "</tr>"){
//                 set_data = false;
//                 next_data = false;
//                 en.clear();
//                 ru.clear();
//                 code.clear();
//                 iter = 0;
//             }
//             if(set_data){
//                 if(pre_line == "<p>"){
//                     next_data = true;
//                 }
                
//                 std::size_t pos = line.find('<');
//                 if(next_data && pos == std::string::npos){
//                     if(iter == 0){
//                         en = line;
//                     }else if(iter == 1){
//                         ru = line;
//                     }else if(iter == 2){
//                         code = line;
//                         contry[code] = {en, ru};
//                         set_data = false;
//                     }
//                     iter++;
//                 }
//             }
//             pre_line = line;
//         }
//         std::ofstream ru_file("countrys/ru/country_name.len", std::ios::trunc);
//         std::ofstream en_file("countrys/en/country_name.len", std::ios::trunc);
//         for (auto &&i : contry){
//             std::cout << i.first ;
//             for (auto &&iter : i.second){
//                 std::cout << " " <<  iter;
//             }
//             std::cout << std::endl;
//             std::string write{"code: \""};
//             write.append(i.first).append("\"\n");
//             en_file << write << "len: " << "\""<< i.second[0] <<"\"\n\n";
//             ru_file << write << "len: " << "\""<< i.second[1] <<"\"\n\n";
            
//         }
//         ru_file.close();
//         en_file.close();
//     }else{
//         std::cout<< "not exist: " << file_name << std::endl;
//     }
// }


// config.json
// {
//     "canto_temp": {
//         "templates_dir": "templates/",
//         "mode": "precompile",           // "precompile" или "on_demand"
//         "watch_changes": false,          // true только для разработки
//         "cache_compiled": true,          // кэшировать скомпилированные в память
//         "extension": ".html",
//         "strict_mode": true,             // ошибка если переменная не найдена
//         "auto_escape": true              // экранировать HTML по умолчанию
//     }
// }

/*
    V   abs
    V   batch
    V    capitalize
    V    column
        convert_encoding
    V    country_name
    V    currency_name
        currency_symbol
        data_uri
        date
        date_modify
    V    default
    V    escape
        filter
        find
    V    first
    V    format
        format_currency
        format_date
        format_datetime
        format_number
        format_time
        html_to_markdown
        inky_to_html
        inline_css
    V    join
    V    json_encode
    V    keys
        language_name
    V    last
    V    length
        locale_name
    V   lower
        map
        markdown_to_html
    V    merge
    V    nl2br
        number_format
        plural
        raw
        reduce
    V    replace
    V    reverse
    V    round
        shuffle
        singular
        slice
        slug
        sort
        spaceless
        split
        striptags
        timezone_name
        title
        trim
        u
    V   upper
        url_encode
*/

/* ToDo list
    Вывод предупреждения для отладки
    Создать throw объект для обработки ошибок
    Основные инструкции
    https://ruden.github.io/twig-docs-ru/templates.html
*/
/**
 * Выполнить:
 * V Оптимизировать выполнение кода по скорости
 * V Исправить появление лишних символов в вёрстке
 * V Добавить удаление переходов на новую строку
 * V Добавить удаление лишних пробелов
 * V Добавить список тэгов, где не трогать схлопывание
 * ToDo Проверить работу остальных инструкций
 * ToDo Доделать и проверить Readmy
Первая волна (простые и часто нужные):
 * V trim
 * split
 * title
 * striptags (алиас)
 * raw
 * floor, ceil
 * number_format

Вторая волна (чуть сложнее):
 * sort
 * slice
 * unique
 * shuffle
 * url_encode
 * spaceless

Третья волна (требуют функций/лямбд или внешних зависимостей):
 * filter, map, reduce (нужны стрелочные функции в синтаксисе)
 * date, date_modify (нужна работа с датами)
 * truncate, slug, wordwrap (не встроены в Twig, но полезны)

 * ToDo Оптимизация: В ifInstruction по taken если false можно скипать весь блок
 * Выполнил:
 * Оптимизировано выполнение кода по скорости
 * Исправлено появление лишних символов в вёрстке
 * Добавлено схлопывание лишних пробелов
 * Добавлен список тэгов, где не трогать схлопывание
 * Удаление HTML тэгов strip_html
 * Исправить работу parent функции
 * Экранирование HTML
 * Добавление инструкций клиента
 * Добавление фильтров клиента
 * Реализовать некоторые стандартные фильтры
 * Добавлен тег for
 * Наследование шаблонов 
 * Перенести getBoolDicVar, isEmptyDicVar и compare в tools
 * Включение других шаблонов (include)
 * Тернарный оператор
 * Оператор нулевой коалесценции
 * Создание кастомных переменных
 * Создать токены (с набором символов) для чтения синтаксиса
 * Условные блоки
 * Фильтры
 * Вставка комментария
 * Доступ к переменным
 * Доступ к элементам массива
 * Доступ к vector
 */

int main(){ // int argc, char *argv[]
    // std::string str{"&gt;  A 'quote' is <b>\"bold\"</b>   &frasl;"};
    // std::cout <<
    //     canto_temp::parser_logic::htmlEscaping(str)
    // << std::endl;
    // testVar();
    // parserMony();
    // parserLang();
    // exit(0);
    // return 0;
    // listTest();


    std::vector<std::map<std::string, nlohmann::json>> xs;
    xs.push_back({
        { "enable", true },
        { "url", "http://example.com" },
        { "value", "Example" },
    });
    xs.push_back({
        { "enable", false },
        { "url", "undefined" },
        { "value", std::vector<int>{1,2,3,4,5,6,7,8,9} },
    });
    xs.push_back({
        { "enable", true },
        { "url", "http://google.com" },
        { "value", "Google" },
    });

    std::map<std::string, nlohmann::json> list_vars;
    list_vars["title"] = "Sample Site";
    list_vars["xs"] = xs;
    std::map<std::string, nlohmann::json> par;
    par["comments"] = "string";
    par["comments1"] = "d";
    list_vars["content"] = par;
    list_vars["count"] = 1;

    list_vars["items"] = {
        "user1", "user2", "user3", "user4", "user5", "user6", "user7"
    };


    // std::string file_name{"tests/if_else/source4.html"};
    std::string file_name{"public/view/html/index/index.html"};
    std::string output{};

    ContentSettings contentSettings;
    canto_temp::Parser parser;

    contentSettings.setFileName(file_name);
    std::vector<std::string> v{"nospace"};
    std::shared_ptr<canto_temp::ParamsSettings> ps =
        std::make_shared<canto_temp::ParamsSettings>(v);
    ps->setFlag(
        (int)canto_temp::Params::collapse_space
        // | (int)canto_temp::Params::collapse_line_feed
        | (int)canto_temp::Params::remove_line_feed 
    );
    
    parser.initParser(
        output,
        contentSettings
        , ps
    );
    
    parser.assign(list_vars);
    parser.render();

    output.append(1, '\n');
    std::cout << output << std::endl;
    parser.shutdown();
    output.clear();

    return 0;
    
}
// g++ -std=c++20 -fPIC -shared -Wall -Wextra -static  -Iinclude -Iinclude/content_reader -Iinclude/canto_temp -Iinclude/canto_temp/parser_logic -o output/libcantotemp.so src/canto_temp/Parser.o src/canto_temp/parser_logic/Extends.o src/canto_temp/parser_logic/Tag.o src/canto_temp/parser_logic/Token.o src/canto_temp/parser_logic/tools.o src/canto_temp/parser_logic/Variables.o -lcontentreader -Llib