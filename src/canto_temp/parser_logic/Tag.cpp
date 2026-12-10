#include "canto_temp/parser_logic/Tag.hpp"

char canto_temp::Tag::localNext(void) {
    --(*iter_count_);
    return container_->next();
}

char canto_temp::Tag::update(void){
    current_ = container_->current();
    next_init_ = false;
    return current_;
}

char canto_temp::Tag::backward(void){
    next_ = current_;
    next_init_ = false;
    current_ = container_->backward();
    return current_;
}

char canto_temp::Tag::peekNext() {
    if (!next_init_) {
        next_ = localNext();
    }
    return next_;
}

void canto_temp::Tag::invalidateNext() {
    next_init_ = true;
}

char canto_temp::Tag::next() {
    if (next_init_) {
        current_ = next_;
        next_init_ = false;
    } else {
        current_ = localNext();
    }
    initCurrent();
    return current_;
}

void canto_temp::Tag::initCurrent() {
    // current_ = container_->current();
    init();
}

void canto_temp::Tag::collapseSpaces() {
    if (next_init_ && next_ != ' ') return;
    char next_c = 0;
    while (true) {
        if (*iter_count_ <= 0) return;
        next_c = localNext();
        if (next_c != ' ') {
            next_ = next_c;
            next_init_ = true;
            return;
        }
    }
}

void canto_temp::Tag::init() {
    if (*iter_count_ <= 0) {
        cell_ = Cell::eof;
        return;
    }

    if (current_ == ' ') {
        collapseSpaces();
        cell_ = Cell::space;
        return;
    }

    if (current_ == '\n') {
        cell_ = Cell::line_feed;
        return;
    }

    if (current_ >= '0' && current_ <= '9') {
        cell_ = Cell::number;
        return;
    }

    switch (current_) {
        case '{':
            peekNext();
            if (next_ == '{')       cell_ = Cell::var_open;
            else if (next_ == '%')  cell_ = Cell::instruction_open;
            else if (next_ == '#')  cell_ = Cell::comment_open;
            else { invalidateNext(); cell_ = Cell::id; }
            return;

        case '}':
            peekNext();
            if (next_ == '}')  cell_ = Cell::var_close;
            else { invalidateNext(); cell_ = Cell::id; }
            return;

        case '#':
            peekNext();
            if (next_ == '}')  cell_ = Cell::comment_close;
            else { invalidateNext(); cell_ = Cell::id; }
            return;

        case '%':
            peekNext();
            if (next_ == '}')  cell_ = Cell::instruction_close;
            else { invalidateNext(); cell_ = Cell::id; }
            return;

        default:
            cell_ = Cell::id;
            return;
    }
}

char canto_temp::Tag::getNext()    { return next_; }
char canto_temp::Tag::getCurrent() { return current_; }