#include "canto_temp/CantoTemp.hpp"

extern "C" {
    PLUGIN_EXPORT canto_temp::CantoTempPlugin* createPluginCantoTemp(){
        return new canto_temp::CantoTemp();
    };
}

    

void canto_temp::CantoTemp::initialize(
    std::string&& output, std::string&& file_name
){
    ContentSettings contentSettings;
    
    // contentSettings.setContent(content);
    contentSettings.setFileName(file_name);
    parser.initParser(output, contentSettings);
}

void canto_temp::CantoTemp::assign(
    std::map<std::string, nlohmann::json>& dict
){
    parser.assign(dict);
}

void canto_temp::CantoTemp::assign(
    std::string& key, nlohmann::json& dict
){
    parser.assign(key, dict);
}

void canto_temp::CantoTemp::render(){
    parser.render();
}

void canto_temp::CantoTemp::shutdown(){
    parser.shutdown();
}
