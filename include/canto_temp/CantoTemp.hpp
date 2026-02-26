#ifndef CANTO_TEMP_HPP
#define CANTO_TEMP_HPP

#include <iostream>
#include "/media/tolsedum/user/IT/progects/my_site/include/canto_temp/CantoTempPlugin.hpp"
// #include "/media/tolsedum/user/IT/Поделки/для тестов/include/canto_temp/CantoTempPlugin.hpp"

#include "canto_temp/Parser.hpp"
#include "ContentReader.hpp"

namespace canto_temp{
    class PLUGIN_EXPORT CantoTemp : public CantoTempPlugin{
protected:
    Parser parser;
public:
    CantoTemp(){};
    ~CantoTemp(){};

    
    void initialize(std::string&&, std::string&&) override;
    void assign(std::map<std::string, nlohmann::json>&) override;
    void assign(std::string&, nlohmann::json&) override;
    void render() override;
    void shutdown() override;

    std::string getName() const override {return "CantoTemp";};
    std::string getVersion() const override {return "0.0.1";};
    
};
}


#endif // CANTO_TEMP_HPP