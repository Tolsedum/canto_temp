#include "canto_temp/parser_logic/Extends.hpp"

canto_temp::parser_logic::Block* 
canto_temp::parser_logic::Extends::getBlock(
    std::string block_name
){
    auto iter = child_block_list_.find(block_name); 
    return iter != child_block_list_.end() ? &iter->second : nullptr;
    // if(iter != child_block_list_.end()){
    //     return &iter->second;
    // }
    // return Block();
}
std::vector<canto_temp::parser_logic::Block>
canto_temp::parser_logic::Extends::getBlockContent(
    std::string name_block, Tag &tag
){
    parser_logic::Block newBlock(name_block);
    std::vector<parser_logic::Block> ret_value{};
    
    while (tag.getIterCount()){
        Tag::Cell cell = tag.getCell();
        if(cell == Tag::Cell::eof){
            break;
        }else if(cell == Tag::Cell::var_open){
            tag.next();
            parser_logic::skipSpace(tag);
            std::string word = 
                parser_logic::getWord(tag, Tag::Cell::id);
            if(word == "parent()"){
                newBlock.setInsertParentContent(true);
                newBlock.append("<--@"+name_block+"@-->");
                parser_logic::skipBy(tag, Tag::Cell::var_close);
            }else{
                newBlock.append(
                    "{{" 
                    + word 
                    + parser_logic::getStringByCell(
                        tag, Tag::Cell::var_close)
                    + "}}"
                );
            }
        }else if(cell == Tag::Cell::instruction_open){
            tag.next();
            parser_logic::skipSpace(tag);
            std::string word = 
                parser_logic::getWord(tag, Tag::Cell::id);
            if(word == "block"){
                parser_logic::skipSpace(tag);
                word = parser_logic::getWord(tag, Tag::Cell::id);
                parser_logic::skipBy (
                    tag, Tag::Cell::instruction_close
                );
                tag.next();
                Block* child_block = getBlock(word);
                if(child_block){
                    if(child_block->getNameBlock().empty()){
                        child_block->setBlockName(word);
                    }
                    
                    for (auto &&bl : getBlockContent(word, tag)){
                        // ret_value.push_back(bl);
                        child_block->appendChild(bl);
                    }
                    if(child_block->notEmpty()){
                        newBlock.appendChild(*child_block);
                        newBlock.append(
                            "<--@" + child_block->getNameBlock() + "@-->"
                        );
                    }
                }
                
                newBlock.append(tag.getCurrent());
            }else if(word == "endblock"){
                parser_logic::skipBy(
                    tag, 
                    Tag::Cell::instruction_close
                );
                tag.next();
                break;
            }else{
                newBlock.append(
                    "{%" 
                    + word 
                    + parser_logic::getStringByCell(
                        tag, Tag::Cell::instruction_close)
                    + "%}"
                );
            }
        }else{
            newBlock.append(tag.getCurrent());
        }
        tag.next();
    }
    
    if(newBlock.notEmpty()){
        ret_value.push_back(newBlock);
    }
    return ret_value;
}

void canto_temp::parser_logic::Extends::setBlock(
    std::string name_block, Tag &tag
){
    if(save_blocks_){
        for (auto &&block : getBlockContent(name_block, tag)){
            if(block.notEmpty()){
                child_block_list_[name_block] = block;
            }
        }
    }
}

void canto_temp::parser_logic::Extends::render(std::string& output){
    std::cout << output << std::endl;
}