#ifndef VIEW_CONNECTOR_HPP
#define VIEW_CONNECTOR_HPP

#include "json.hpp"
#include "canto_temp/Parser.hpp"

namespace view{
    class ViewConnector{
    public:
        ViewConnector() = default;
        virtual ~ViewConnector(){};

        virtual void assign(nlohmann::json&&) = 0;
        virtual void assign(std::string&&, nlohmann::json&&) = 0;
        virtual void render() = 0;
    };

    class View: public ViewConnector{
    protected:
        canto_temp::Parser parser_;
    public:
        View(){};
        ~View(){};

        void assign(nlohmann::json&&);
        void assign(std::string&&, nlohmann::json&&);
        void render();
        void initParser(
            std::string& output,
            ContentSettings& contentSettings
        );
    };
} // namespace view

// Макрос для экспорта символов (зависит от компилятора)
#ifdef _WIN32
    #define PLUGIN_EXPORT __declspec(dllexport)
#else
    #define PLUGIN_EXPORT __attribute__((visibility("default")))
#endif

// Функция, которую должен экспортировать каждый плагин
extern "C" {
    PLUGIN_EXPORT view::View* getView(){
        return new view::View();
    };
}

#endif // VIEW_CONNECTOR_HPP
