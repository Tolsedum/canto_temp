#ifndef BLOCK_HPP
#define BLOCK_HPP

// #include <cmath>
#include <string>
#include "canto_temp/parser_logic/Tag.hpp"
#include "canto_temp/parser_logic/Variables.hpp"

namespace canto_temp{
namespace parser_logic{

    class Block{

        bool insert_parent_content_;
        std::string block_name_, content_;
        std::vector<Block> child_;

    public:
        Block(
            std::string block_name,
            std::string content,
            bool insert_parent_content
        )
            : insert_parent_content_(insert_parent_content)
            , block_name_(block_name)
            , content_(content)
        {};
        Block(
            std::string block_name
        )
            : block_name_(block_name)
        {
            insert_parent_content_ = false;
        };
        Block(){};
        ~Block(){};

        void setContent(std::string str);
        void setInsertParentContent(bool state);
        void setBlockName(std::string);
        void append(char c);
        void append(std::string str);
        void appendChild(Block);
        bool notEmpty();
        bool getInsertParentContent();
        std::string getContent();
        std::string getNameBlock();
    };
}// parser_logic
}// canto_temp

#endif // BLOCK_HPP