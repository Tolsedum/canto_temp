#include "canto_temp/parser_logic/Block.hpp"

void canto_temp::parser_logic::Block::setContent(std::string str){
    content_ = str;
};

void canto_temp::parser_logic::Block::setInsertParentContent(bool state){
    insert_parent_content_ = state;
};

void canto_temp::parser_logic::Block::append(char c){
    content_.append(1, c);
};

void canto_temp::parser_logic::Block::append(std::string str){
    content_.append(str);
};

void canto_temp::parser_logic::Block::appendChild(Block child){
    child_.push_back(child);
}

bool canto_temp::parser_logic::Block::notEmpty(){
    return !content_.empty() || !child_.empty();
};

bool canto_temp::parser_logic::Block::getInsertParentContent(){
    return insert_parent_content_;
};

std::string canto_temp::parser_logic::Block::getNameBlock(){
    return block_name_;
}

std::string canto_temp::parser_logic::Block::getContent(){
    if(!child_.empty()){
        for (auto &&c : child_){
            std::string label{"<--@"+ c.getNameBlock() +"@-->"};
            if(std::size_t pos = content_.find(label);
                pos != std::string::npos
            ){
                std::string tmp{content_.substr(0, pos)};
                content_.erase(0, pos + label.length());
                tmp.append(c.getContent() + content_);
                
                content_ = tmp;
            }else{
                content_.append(c.getContent());
            }
        }
    }
    
    return content_;
};

void canto_temp::parser_logic::Block::
setBlockName(std::string name){
    block_name_ = name;
}