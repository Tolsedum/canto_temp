#ifndef PARSER_HPP
#define PARSER_HPP

// #include "ContentReader.hpp"
#include "canto_temp/parser_logic/Extends.hpp"
#include "debug_log.hpp"

namespace canto_temp{
    struct IfBranch {
        std::string condition;
        std::string body;
    };

    struct IfNode {
        std::vector<IfBranch> branches;
    };

    /**
     * @brief Набор параметров управления обработкой контента
     */
    enum class Params{
        /// Схлопывать множественные пробелы в один.
        collapse_space = 1 << 0,
        /// Схлопывать последовательности переносов строк (LF/CR) в один символ переноса.
        collapse_line_feed = 1 << 1,
        /// Полностью удалять символы переноса строки.
        remove_line_feed = 1 << 2
    };
/*
    collapse_space - Схлопывать всегда если не стоит исключения
    collapse_line_feed - Схлопывать всегда
    remove_line_feed - Схлопывать всегда
*/
    inline std::vector<std::string> params_str{
        "colaps_space", "colapse_line_feed", "remove_line_feed"
    };

    struct ParamsSettings{
        bool use_tag;
        unsigned int params;
        std::vector<std::string> exclude_tags;
        ParamsSettings();
        ParamsSettings(std::vector<std::string> exclude_tags);

        void setUseTag(bool state);
        void setFlag(unsigned int flag);
        void unsetFlag(unsigned int flag);
        bool isFlagExists(unsigned int flag);
        bool isTagExists(const std::string& tag_name);
        bool isActive();
        bool useTags();
    };


    class Parser{
        bool if_exit_, is_append_;
        int iter_count_;
        std::shared_ptr<ParamsSettings> paramsSettings_;
        std::string* output_;
        ContentReader container_;
        std::shared_ptr<parser_logic::Variables> var_controller_;
        std::shared_ptr<parser_logic::Extends> extends_;
        // std::map<std::string, nlohmann::json> obj_list_;
        // std::map<std::string, > tagExeptions;
        nlohmann::json obj_list_;
        std::map<std::string, std::function
            <void(Tag&)>
        > instructions_;
        

        
        void append(char c);
        void append(const std::string& str);
        void append(const std::string&& str);

        void print();

        void renderBody(const std::string& body);

        /**
         * For class constructor
         */
        void contentInit(ContentSettings&& contentSettings);
        void contentInit(
            ContentSettings&& contentSettings,
            std::shared_ptr<ParamsSettings> paramsSettings
        );
        
        /**
         * @brief Get instruction ( {%instruction%} )
         * @return String result
         */
        void readInstruction(
            const std::string& instruction, Tag &tag
        );

        void stashComments();

        std::string readInstructionContent(
            std::string instruction_name, std::string tag
        );
        std::string eraseByNidle(
            std::string& str, std::string nidle
        );
        bool breakLogic(
            const std::string& instruction_name,
            const std::string& tag_name, 
            Tag& tag
        );

        void forFunctionBody(std::string content);
        void renderExtensions();

        /********************* Instructions *********************/
        void extendsInstruction(Tag &tag);
        void blockInstruction(Tag &tag);
        void ifInstruction(Tag &tag);
        void ifInstructionOrig(Tag &tag);
        void setInstruction(Tag &tag);
        void includeInstruction(Tag &tag);
        void forInstruction(Tag &tag);
        /********************* END Instructions *********************/
    public:
        Parser(){}
        Parser(
            std::string& output,
            ContentSettings& contentSettings
        );
        Parser(
            std::string&& output,
            ContentSettings&& contentSettings
        );
        Parser(
            std::string& output,
            ContentSettings& contentSettings,
            std::shared_ptr<parser_logic::Extends> extend
        );
        Parser(
            std::string& output,
            ContentSettings& contentSettings,
            std::shared_ptr<parser_logic::Extends> extend,
            std::shared_ptr<ParamsSettings> paramsSettings
        );

        Parser(
            std::string&& output,
            ContentSettings&& contentSettings,
            std::shared_ptr<ParamsSettings> paramsSettings
        );
        
        ~Parser(){};

        void initParser(
            std::string& output,
            ContentSettings& contentSettings
        );
        void initParser(
            std::string& output,
            ContentSettings& contentSettings,
            std::shared_ptr<ParamsSettings> paramsSettings
        );
        
        void shutdown();

        void assign(std::map<std::string, nlohmann::json>&);
        void assign(std::string&, nlohmann::json&);
        void assign(nlohmann::json&);

        void assign(std::map<std::string, nlohmann::json>&&);
        void assign(std::string&&, nlohmann::json&&);
        void assign(nlohmann::json&&);

        void render();
        void render(
            std::string input_instruction
        );
        void render(
            std::map<std::string, nlohmann::json> data
        );

        void addFilterFunctions(
            std::string& func_name, 
            std::function<void(nlohmann::json&, nlohmann::json)>
        );

        void addInstructionFunction(
            std::string& func_name, 
            std::function<void(Tag&)>
        );

        Tag initTag(ContentReader &container, int &iter_count);
        Tag initTag(
            ContentReader &container,
            int &iter_count,
            bool collapse_space,
            bool collapse_feed_line,
            bool remove_line_feed
        );

        bool isAppend(){return is_append_;};


    };
};

#endif // PARSER_HPP