#ifndef TAG_HPP
#define TAG_HPP

#include "ContentReader.hpp"
#include "debug_log.hpp"

namespace canto_temp{
    class Tag{
    public:
        enum class Cell{
            id,
            number,
            var_open,            // {{
            var_close,           // }}
            instruction_open,    // {%
            instruction_close,   // %}
            comment_open,        // {#
            comment_close,       // #}
            space,
            unknown,
            eof,
            line_feed           // /n
        };

    private:
        bool next_init_;
        char current_, next_;
        int *iter_count_;
        Cell cell_;
        std::shared_ptr<ContentReader> container_;
        
        char localNext(void);
    public:
        Tag(ContentReader &container, int &iter_count){
            container_ = std::make_shared<ContentReader>(container);
            current_ = container_->current();
            next_init_ = false;
            iter_count_ = &iter_count; //container.size() - container.pos()+1;
            init();
        };
        ~Tag(){};

        void print(){container_->print();};
        void initCurrent();
        void init();
        void invalidateNext();
        void collapseSpaces();
        bool skipSpaces();
        char update(void);
        char next();
        char backward(void);
        char getNext();
        char getCurrent();
        char peekNext();
        int getIterCount(){return (*iter_count_);};
        Cell getCell(){return cell_;};
        
    };
}
#endif // TAG_HPP