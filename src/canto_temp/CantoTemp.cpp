#include "canto_temp/CantoTemp.hpp"

// extern "C" {
//     PLUGIN_EXPORT canto_temp::CantoTempPlugin* createPluginCantoTemp(){
//         return new canto_temp::CantoTemp();
//     };
// }
extern "C" {
    TemplateEngine* create() { return new canto_temp::CantoTemp(); }
    void destroy(TemplateEngine* p) { delete p; }
}

// extern "C" {
//     PLUGIN_EXPORT TemplateEngine* createPluginTemplate(){
//         return new canto_temp::CantoTemp();
//     }
// }


void canto_temp::CantoTemp::initializeContent(
    std::string&& output, std::string&& content
){
    ContentSettings contentSettings;
    
    contentSettings.setContent(content);
    parser.initParser(output, contentSettings);
}

void canto_temp::CantoTemp::initializeFile(
    std::string&& output, std::string&& file_name
){
    ContentSettings contentSettings;
    
    contentSettings.setFileName(file_name);
    parser.initParser(output, contentSettings);
}

void canto_temp::CantoTemp::assign(
    std::map<std::string, nlohmann::json>&& dict
){
    parser.assign(std::move(dict));
}

void canto_temp::CantoTemp::assign(
    std::string&& key, nlohmann::json&& dict
){
    parser.assign(std::move(key), std::move(dict));
}

void canto_temp::CantoTemp::assign(
    nlohmann::json&& dict
){
    parser.assign(std::move(dict));
}

void canto_temp::CantoTemp::render(){
    parser.render();
}

void canto_temp::CantoTemp::shutdown(){
    parser.shutdown();
}
