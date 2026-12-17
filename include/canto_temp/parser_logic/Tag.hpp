#ifndef TAG_HPP
#define TAG_HPP

#include "ContentReader.hpp"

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
        bool tag_is_init_
            , next_init_
            , collapse_space_
            , collapse_feed_line_
            , remove_line_feed_;

        char current_, next_;
        int *iter_count_;
        Cell cell_;
        std::shared_ptr<ContentReader> container_;
        
        char localNext(void);
    public:
        Tag(ContentReader &container, int &iter_count);
        Tag(
            ContentReader &container,
            int &iter_count,
            bool collapse_space,
            bool collapse_feed_line,
            bool remove_line_feed
        );
        ~Tag(){};

        void print(){container_->print();};
        // void initCurrent();
        /** Изменение состояния схлопывания */
        void setColapsedSpace(bool state);
        bool getColapsedSpace(){return collapse_space_;};
        void init();
        void invalidateNext();
        void collapseSpaces();
        void collapse(char c);
        bool collapseFeedLine();
        bool isInit(){return tag_is_init_;};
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