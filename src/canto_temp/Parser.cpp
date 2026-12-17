#include "canto_temp/Parser.hpp"

namespace canto_temp{

ParamsSettings::ParamsSettings(){
    params = 0;
    use_tag = false;
}
ParamsSettings::ParamsSettings(
    std::vector<std::string> tags
){
    params = 0;
    for (auto &&tag : tags){
        exclude_tags.push_back(tag);
    }
    use_tag = !exclude_tags.empty();
}

void ParamsSettings::setUseTag(bool state){
    use_tag = state;
}

void ParamsSettings::setFlag(unsigned int flag){
    params |= flag;
}

void ParamsSettings::unsetFlag(unsigned int flag){
    params ^= flag;
}

bool ParamsSettings::isFlagExists(unsigned int flag){
    return params & flag;
}

bool ParamsSettings::isTagExists(const std::string& tag_name){
    for (auto &&exclude_tag_name : exclude_tags){
        if(exclude_tag_name == tag_name) return true;
    }
    return false;
}

bool ParamsSettings::isActive(){
    return params > 0;
}

bool ParamsSettings::useTags(){
    return use_tag;
}

/***************************** Public *****************************/
Parser::Parser(
    std::string& output,
    ContentSettings& contentSettings
): output_(&output){
    contentInit(ContentSettings{contentSettings});
}

Parser::Parser(
    std::string&& output,
    ContentSettings&& contentSettings
) : output_(&output){
    contentInit(std::move(contentSettings));
}

Parser::Parser(
    std::string& output,
    ContentSettings& contentSettings,
    std::shared_ptr<parser_logic::Extends> extend
) : output_(&output)
    , extends_(extend){
    contentInit(std::forward<ContentSettings>(contentSettings));
}

Parser::Parser(
    std::string& output,
    ContentSettings& contentSettings,
    std::shared_ptr<parser_logic::Extends> extend,
    std::shared_ptr<ParamsSettings> paramsSettings
) : output_(&output)
    , extends_(extend){
    contentInit(
        std::forward<ContentSettings>(contentSettings),
        paramsSettings
    );
}
Parser::Parser(
    std::string&& output,
    ContentSettings&& contentSettings,
    std::shared_ptr<ParamsSettings> paramsSettings
) : output_(&output){
    contentInit(
        std::forward<ContentSettings>(contentSettings),
        paramsSettings
    );
}

Tag Parser::initTag(
    ContentReader &container,
    int &iter_count,
    bool collapse_space,
    bool collapse_line_feed,
    bool remove_line_feed
){
    Tag tag = Tag(
        container, 
        iter_count,
        collapse_space,
        collapse_line_feed,
        remove_line_feed
    );
    return tag;
}



void Parser::contentInit(
    ContentSettings&& contentSettings,
    std::shared_ptr<ParamsSettings> paramsSettings
){
    paramsSettings_ = paramsSettings;
    contentInit(std::forward<ContentSettings>(contentSettings));
}

void Parser::contentInit(
    ContentSettings&& contentSettings
){
    
    if_exit_ = false;
    is_append_ = false;
    container_.contentInit(
        std::forward<ContentSettings>(contentSettings)
    );
    iter_count_ = container_.size() - container_.pos();
    var_controller_ = std::make_shared<parser_logic::Variables>(
        &obj_list_, container_, iter_count_
    );
    
    if(!extends_){
        extends_ = std::make_shared<parser_logic::Extends>(
            var_controller_
        );
    }
}

void Parser::shutdown(){
    if_exit_ = false;
    is_append_ = false;
    container_.clear();
    iter_count_ = 0;
    var_controller_.reset();
    extends_.reset();
    obj_list_.clear();
    output_ = nullptr;
}

void Parser::initParser(
    std::string& output,
    ContentSettings& contentSettings
){
    output_ = &output;
    contentInit(ContentSettings{contentSettings});
}

void Parser::initParser(
    std::string& output,
    ContentSettings& contentSettings,
    std::shared_ptr<ParamsSettings> paramsSettings
){
    output_ = &output;
    contentInit(ContentSettings{contentSettings}, paramsSettings);
}

void Parser::assign(
    std::map<std::string, nlohmann::json>& list
){
    for (auto& [key, value] : list){
        obj_list_[key] = value;
    }
}

void Parser::assign(
    std::string& key, nlohmann::json& obj
){
    // obj_list_.insert(std::pair<std::string, nlohmann::json>(key, obj));
    obj_list_[key] = obj;
}

void Parser::assign(
    nlohmann::json& obj
){
    // obj_list_.insert(std::pair<std::string, nlohmann::json>(key, obj));
    obj_list_ = obj;
}

void Parser::assign(
    std::map<std::string, nlohmann::json>&& list
){
    for (auto& [key, value] : list){
        obj_list_[key] = value;
    }
}

void Parser::assign(
    std::string&& key, nlohmann::json&& obj
){
    obj_list_[std::move(key)] = std::move(obj);
}

void Parser::assign(
    nlohmann::json&& obj
){
    obj_list_ = std::move(obj);
}

bool Parser::breakLogic(
    const std::string& instruction_name,
    const std::string& tag_name,
    Tag& tag
){
    bool result = false;
    if("end" + tag_name == instruction_name){
        result = true;
        if(tag_name == "if"){
            if_exit_ = true;
        }
        parser_logic::skipBy(
            tag, Tag::Cell::instruction_close
        );
    }else if(
        tag_name == "if"
        && (
            instruction_name == "else"
            || instruction_name == "elseif"
        )
    ){
        if_exit_ = false;
        result = true;
    }
    
    return result;
}

void Parser::append(char c){
    output_->push_back(c);
    is_append_ = true;
}
void Parser::append(const std::string& str){
    output_->append(str);
    is_append_ = true;
}

void Parser::append(const std::string&& str){
    output_->append(std::move(str));
    is_append_ = true;
}

void Parser::print(){
    std::cout << std::endl 
        << "-----------print BEGIN-----------" << std::endl;
    container_.print();
    std::cout 
        << "----------------------" << std::endl
        << "output: "<< *output_ << std::endl
        << "-----------print END-----------" 
    << std::endl;
}

void Parser::render(){
    render("");
}

void Parser::render(
    std::string input_instruction
){
    bool not_skip_append = true;
    // ToDo use_tags надо передовать родителем. Так как наследник если встретит правильный тэг, выключит его и будет удалять пробелы там где не надо
    bool use_tags = paramsSettings_->useTags();
    
    Tag tag = initTag(
        container_, 
        iter_count_,
        paramsSettings_->isFlagExists((int)Params::collapse_space),
        paramsSettings_->isFlagExists((int)Params::collapse_line_feed),
        paramsSettings_->isFlagExists((int)Params::remove_line_feed)
    );
    
    int count_open_tag = 0;
    
    std::string tag_name{};

    while (container_.isNotEnd()){
        try{
            
            Tag::Cell cell = tag.getCell();
            char current = tag.getCurrent();
            if(use_tags){
                if(current == '<'){
                    parser_logic::skipSpace(tag);
                    tag.next();
                    std::string name = 
                        parser_logic::getStringByChars(
                            tag, {' ','>', '"', '\''}
                        );
                    // std::cout 
                    //     << std::string("/" + tag_name) << " "<< name
                    // << std::endl;
                    if(!name.empty()){
                        if(std::string("/" + tag_name) == name){
                            --count_open_tag;
                            if(count_open_tag == 0){
                                tag.setColapsedSpace(true);
                                paramsSettings_->setUseTag(true);
                                paramsSettings_->setFlag(
                                    (int)Params::collapse_space
                                );
                                tag_name.clear();
                            }
                        }else if(tag_name == name){
                            ++count_open_tag;
                        }else if(
                            count_open_tag == 0
                            && paramsSettings_->isTagExists(name)
                        ){
                            tag_name = name;
                            tag.setColapsedSpace(false);
                            paramsSettings_->setUseTag(false);
                            paramsSettings_->unsetFlag(
                                (int)Params::collapse_space
                            );
                            ++count_open_tag;
                        }
                    }
                    // tag.update();
                    append(current);
                    append(name);
                    continue;
                }
            }
            
            if(cell == Tag::Cell::line_feed){
                append(current);
            }else if(cell == Tag::Cell::eof){
                not_skip_append = false;
                append(current);
                break;
            }else if(cell == Tag::Cell::var_open){
                tag.next();
                std::string str = 
                    var_controller_->getVar();
                    tag.update();
                if(!str.empty()){
                    append(std::move(str));
                }
            }else if(cell == Tag::Cell::instruction_open){
                tag.next();
                parser_logic::skipSpace(tag);
                std::string instruction_name = parser_logic::getWord(
                    tag, Tag::Cell::id
                );
                
                if(input_instruction.empty() 
                    && instruction_name != "extends"
                ){
                    input_instruction = instruction_name;
                }
                not_skip_append = false;
                
                if(!instruction_name.empty() && breakLogic(
                    instruction_name, input_instruction, tag
                )){
                    break;
                }
                tag.init();
                readInstruction(
                    instruction_name, tag
                );
                parser_logic::skipSpace(tag);
                if(tag.getCell() == Tag::Cell::eof){
                    not_skip_append = false;
                    break;
                }
            }else if(cell == Tag::Cell::comment_open){
                parser_logic::skipBy (
                    tag, Tag::Cell::comment_close
                );
            }else if(cell == Tag::Cell::id
                || cell == Tag::Cell::space
                || cell == Tag::Cell::number
            ){
                append(current);
            }
            // else if(cell == Tag::Cell::unknown){
            //     // ToDo error
            // }else if(
            //     cell == Tag::Cell::var_close
            //     || cell == Tag::Cell::instruction_close
            //     || cell == Tag::Cell::comment_close
            // ){

            // }
        }catch(const std::string& e){
            append(e);
        }
        
        if(container_.isEnd()){
            not_skip_append = false;
            break;
        }
        if(not_skip_append){
            tag.next();
        }
            
        not_skip_append = true;
    }
    if(not_skip_append){
        append(tag.getCurrent());
    }
    renderExtensions();
}

void Parser::render(
    std::map<std::string, nlohmann::json> list
){
    assign(list);
    render();
}

void Parser::addFilterFunctions(
    std::string& func_name, 
    std::function<void(nlohmann::json&, nlohmann::json)> f
){
    var_controller_->addFilterFunctions(func_name, f);
}

void Parser::addInstructionFunction(
    std::string& func_name, 
    std::function<void(Tag&)> func
){
    if(instructions_.find(func_name) == instructions_.end()){
        instructions_[func_name] = func;
    }else{
        // ToDo throw
        std::cout << "function exists" << std::endl;
    }
}

/***************************** END Public *****************************/

/***************************** Private *****************************/




std::string Parser::eraseByNidle(
    std::string& str, std::string nidle
){
    std::string first{str};
    std::size_t pos = str.find(nidle);
    if(pos != std::string::npos){
        first.erase(pos);
        str.erase(0, first.size()+1);
    }
    return first;
}

void Parser::readInstruction(
    const std::string& instruction, Tag &tag
){
    std::string value{};
    if(!instruction.empty()){
        if(instruction == "extends"){
            extendsInstruction(tag);
        }else if(instruction == "block"){
            blockInstruction(tag);
        }else if(instruction == "if"){
            ifInstruction(tag);
            // ifInstructionOrig(tag);
        }else if(instruction == "set"){
            setInstruction(tag);
        }else if(instruction == "include"){
            includeInstruction(tag);
        }else if(instruction == "for"){
            forInstruction(tag);
        }else{
            auto f = instructions_.find(instruction);
            if(f != instructions_.end()){
                f->second(tag);
            }
        }
    }
}

void Parser::renderExtensions(){
    if(extends_->getRender()){
        if_exit_ = false;
        ContentSettings contentSettings;
        if(std::filesystem::exists(extends_->getMainFileName())){
            contentSettings.setFileName(extends_->getMainFileName());
            container_.contentInit(
                std::forward<ContentSettings>(contentSettings)
            );
            iter_count_ = container_.size() - container_.pos();
            extends_->setSaveBlocks(false);
            extends_->setRender(false);
            render();
        }else{
            output_->append("File is not exists: " 
                + extends_->getMainFileName()
            );
        }
    }
}

void Parser::extendsInstruction(Tag &tag){
    if(tag.getCell() == Tag::Cell::space){
        parser_logic::skipSpace(tag);
    }
    
    std::string extends_name_ = var_controller_->getVar();
    tag.update();
    if(extends_name_.empty()){
        // ToDo Throw Error
    }
    extends_->setMainFileName(extends_name_);
    extends_->setRender(true);
    parser_logic::skipBy (
        tag, Tag::Cell::instruction_close
    );
}

void Parser::blockInstruction(Tag &tag){
    if(tag.getCell() == Tag::Cell::space){
        parser_logic::skipSpace(tag);
    }
    bool params_state = tag.getColapsedSpace();
    tag.setColapsedSpace(false);

    std::string word = 
        parser_logic::getWord(tag, Tag::Cell::id);

    parser_logic::skipBy (
        tag, Tag::Cell::instruction_close
    );
    tag.next();
    if(extends_->getSaveBlocks()){
        extends_->setBlock(word, tag);
    }else{
        parser_logic::Block* block = extends_->getBlock(word);
        std::string content{};
        if(block){
            if(block->notEmpty()){ 
                content.append(block->getContent());
                if(block->getInsertParentContent()){
                    for (
                        auto &&block2 : extends_->getBlockContent(word, tag)
                    ){
                        std::string label{"<--@"+word+"@-->"};
                        if(std::size_t pos = content.find(label);
                            pos != std::string::npos
                        ){
                            std::string tmp{content.substr(0, pos)};
                            content.erase(0, pos + label.length());
                            tmp.append(block2.getContent() + content);
                            content = tmp;
                        }
                    }
                }
                auto dict = obj_list_;
                ContentSettings contentSettings;
                contentSettings.setContent(content);
                Parser parser(
                    (*output_),
                    contentSettings,
                    extends_,
                    paramsSettings_
                );
                parser.assign(dict);
                parser.render();
            }
            
            if(!block->getInsertParentContent()){
                parser_logic::skipBy (
                    tag, Tag::Cell::instruction_close
                );
                tag.getNext();
            }
        }
    }
    tag.setColapsedSpace(params_state);
}

void Parser::renderBody(const std::string& body) {
    if (body.empty()) return;
    ContentSettings cs;
    cs.setContent(body);

    Parser parser((*output_), cs, extends_, paramsSettings_);
    parser.assign(obj_list_);
    parser.render("if");
}

void Parser::ifInstruction(Tag& tag) {
    // tag стоит на первом символе условия (после skipSpace в render)
    bool taken = parser_logic::getBoolDicVar(
        var_controller_->parseVariable()
    );
    
    tag.update();
    parser_logic::skipBy(tag, Tag::Cell::instruction_close);
    tag.next();   // за %}
    // ! Где-то происходит утечка. По этому поставил коррекцию
    iter_count_ = container_.size() - container_.pos();
    
    std::string body;
    int nested = 0;
    bool rendered = false;

    while (tag.getCell() != Tag::Cell::eof) {
        Tag::Cell cell = tag.getCell();

        if (cell == Tag::Cell::instruction_open) {
            tag.next();
            parser_logic::skipSpace(tag);
            std::string name = parser_logic::getWord(tag, Tag::Cell::id);
            parser_logic::skipSpace(tag);

            if (name == "if" || name == "for" || name == "block") {
                ++nested;
                body.append("{% ")
                    .append(name)
                    .append(" ")
                    .append(parser_logic::getStringByCell(
                        tag, Tag::Cell::instruction_close)
                    )
                    .append(" %}");
            } else if (nested == 0
                    && (name == "elseif" || name == "else" || name == "endif")) {
                if (taken && !rendered) {
                    renderBody(body);
                    rendered = true;
                }
                body.clear();

                if (name == "endif") {
                    while (tag.getCell() != Tag::Cell::instruction_close
                        && tag.getCell() != Tag::Cell::eof) {
                        tag.next();
                    }
                    tag.next();
                    if (tag.getCurrent() == '}') {
                        tag.next();
                    }
                    return;
                }

                if (name == "elseif") {
                    if (!rendered) {
                        taken = parser_logic::getBoolDicVar(
                            var_controller_->parseVariable()
                        );
                        tag.update();
                    }
                    parser_logic::skipBy(tag, Tag::Cell::instruction_close);
                } else { // else
                    taken = !rendered;
                    parser_logic::skipBy(tag, Tag::Cell::instruction_close);
                }
                tag.next();
            } else {
                if ((name == "endif" || name == "endfor"
                     || name == "endblock") && nested > 0) --nested;
                body.append("{% ")
                    .append(name)
                    .append(" ")
                    .append(parser_logic::getStringByCell(
                        tag, Tag::Cell::instruction_close)
                    )
                    .append(" %}");
            }
        }else if(cell == Tag::Cell::var_open){
            // if(tag.getCurrent() == '{'){
            //     tag.next();
            // }
            // body.append(var_controller_->getVar());
            // tag.update();
            tag.next();
            parser_logic::skipSpace(tag);
            std::string name = parser_logic::getWord(
                tag, Tag::Cell::id
            );
            parser_logic::skipSpace(tag);
            body.append("{{ ")
                .append(name)
                .append(parser_logic::getStringByCell(
                    tag, Tag::Cell::var_close
                ))
                .append(" }}");
        }
        else if (cell == Tag::Cell::eof) {
            if (taken && !rendered) renderBody(body);
            return;
        } else {
            body.push_back(tag.getCurrent());
        }
        tag.next();
    }
    if (taken && !rendered) renderBody(body);
}

void Parser::setInstruction(Tag &tag){
    parser_logic::skipSpace(tag);
    std::string name_var = 
        parser_logic::getWord(tag, Tag::Cell::id);
    parser_logic::skipSpace(tag);
    if(tag.getCurrent() == '='){
        tag.next();
    
        var_controller_->setVar(
            name_var, 
            var_controller_->parseVariable()
        );
        tag.update();
    }else{
        // ToDo throw
    }
}

void Parser::forFunctionBody(
    std::string content
){  
    ContentSettings contentSettings;
    contentSettings.setContent(content);
    Parser parser(
        (*output_),
        contentSettings,
        extends_,
        paramsSettings_
    );
    parser.assign(obj_list_);
    parser.render();
}

void Parser::forInstruction(Tag &tag){
    parser_logic::skipSpace(tag);

    std::string key_var= parser_logic::getWord(tag, Tag::Cell::id);
    std::string value_var;
    std::size_t pos = key_var.find(',');
    if(pos != std::string::npos){
        value_var = key_var.substr(pos+1);
        key_var.erase(pos, key_var.size()-1);
    }else{
        value_var = key_var;
        key_var.clear();
    }
    nlohmann::json data = var_controller_->parseVariable();
    
    tag.next();
    
    std::string content = parser_logic::scanContentByCloseTag(
        tag, "for", Tag::Cell::id
    );
    
    if(data.is_string()){
        for (char iter : data.get<std::string>()){
            if(!value_var.empty()){
                obj_list_[value_var] = std::string{iter};
            }
            forFunctionBody(content);
        }
    }else{
        for (auto &&iter : data.items()){
            if(!key_var.empty()){
                obj_list_[key_var] = iter.key();
            }
            if(!value_var.empty()){
                obj_list_[value_var] = iter.value();
            }
            forFunctionBody(content);
        }
    }
    tag.next();
}

void Parser::includeInstruction(Tag &tag){
    parser_logic::skipSpace(tag);
    
    std::string file_name{};
    if(tag.getCurrent() == '"' || tag.getCurrent() == '\''){
        file_name = parser_logic::getWord(
            tag, Tag::Cell::id
        );
        file_name.erase(0, 1);
        file_name.erase(file_name.size()-1, 1);
    }else{
        file_name = 
            var_controller_->getVar();
        tag.update();
    }
    
    if(std::filesystem::exists(file_name)){
        auto dict = obj_list_;
        ContentSettings contentSettings;
        contentSettings.setFileName(file_name);
        Parser parser(
            std::move((*output_)), 
            std::move(contentSettings),
            paramsSettings_
        );
        parser.assign(dict);
        parser.render("include");
    }else {
        // ToDo error
        output_->append("File is not exists: " + file_name);
    }
}


/***************************** END Private *****************************/
}

