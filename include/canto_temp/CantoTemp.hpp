#ifndef CANTO_TEMP_HPP
#define CANTO_TEMP_HPP

// Version 1,1
/**
 *  __________________________________________ 
 * |                                          |
 * |   ╭━━━━┳━━━┳╮╱╱╭━━━┳━━━┳━━━┳╮╱╭┳━╮╭━╮    |
 * |   ┃╭╮╭╮┃╭━╮┃┃╱╱┃╭━╮┃╭━━┻╮╭╮┃┃╱┃┃┃╰╯┃┃    |
 * |   ╰╯┃┃╰┫┃╱┃┃┃╱╱┃╰━━┫╰━━╮┃┃┃┃┃╱┃┃╭╮╭╮┃    |
 * |   ╱╱┃┃╱┃┃╱┃┃┃╱╭╋━━╮┃╭━━╯┃┃┃┃┃╱┃┃┃┃┃┃┃    |
 * |   ╱╱┃┃╱┃╰━╯┃╰━╯┃╰━╯┃╰━━┳╯╰╯┃╰━╯┃┃┃┃┃┃    |
 * |   ╱╱╰╯╱╰━━━┻━━━┻━━━┻━━━┻━━━┻━━━┻╯╰╯╰╯    |
 * |__________________________________________|
 * |                                          |
 * | Permission is hereby granted, free of    |
 * | charge, to any person obtaining a copy of|
 * | of this software and accompanying files, |
 * | to use them without restriction,         |
 * | including, without limitation, the       |
 * | rights to use, copy, modify, merge,      |
 * | publish, distribute, sublicense and/or   |
 * | sell copies of the software. The authors |
 * | or copyright holders shall not be liable |
 * | for any claims, damages or other         |
 * | liability, whether in contract, tort or  |
 * | otherwise, arising out of or in          |
 * | connection with the software or your use |
 * | or other dealings with the software.     |
 * |__________________________________________|
 * |   website: tolsedum.ru                   |
 * |   email: tolsedum@gmail.com              |
 * |   email: tolsedum@yandex.ru              |
 * |__________________________________________|
 */
#include <iostream>
#include "/media/tolsedum/user/IT/progects/my_site/include/Plugins/CantoTemp/TemplateEngine.hpp"
// #include "/media/tolsedum/user/IT/Поделки/для тестов/include/canto_temp/CantoTempPlugin.hpp"

#include "canto_temp/Parser.hpp"
#include "ContentReader.hpp"

namespace canto_temp{
class PLUGIN_EXPORT CantoTemp : public TemplateEngine{
protected:
    Parser parser;
public:
    CantoTemp(){};
    ~CantoTemp(){};

    void initializeFile(std::string&&, std::string&&) override;
    void initializeContent(std::string&&, std::string&&) override;
    void assign(std::map<std::string, nlohmann::json>&&) override;
    void assign(std::string&&, nlohmann::json&&) override;
    void assign(nlohmann::json&&) override;
    void render() override;
    void shutdown() override;

    std::string getName() const override {return "CantoTemp";};
    std::string getVersion() const override {return "1.0.0";};
    
};
}


#endif // CANTO_TEMP_HPP