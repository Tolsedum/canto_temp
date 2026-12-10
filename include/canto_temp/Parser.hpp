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
    class Parser{
        bool if_exit_, is_append_;
        int iter_count_;
        std::string* output_;
        ContentReader container_;
        std::shared_ptr<parser_logic::Variables> var_controller_;
        std::shared_ptr<parser_logic::Extends> extends_;
        // std::map<std::string, nlohmann::json> obj_list_;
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
        
        /**
         * @brief Get instruction ( {%instruction%} )
         * @return String result
         */
        void readInstruction(
            const std::string& instruction, Tag &tag
        );
        /**
         * @brief Start read tag (readVar or readInstruction)
         * @param tag Name tag
         * @return String result
         */
        // std::string readTag(Tag tag);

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
        ~Parser(){};

        void initParser(
            std::string& output,
            ContentSettings& contentSettings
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

        bool isAppend(){return is_append_;};
    };
};

#endif // PARSER_HPP