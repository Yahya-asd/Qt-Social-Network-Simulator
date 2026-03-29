#ifndef MEMORY_H
#define MEMORY_H

#include "post.h"

class Memory : public Post {
private:
    Post* originalPost;

public:
    Memory(const string& id, const string& text, const Date& date, User* author, Post* original);
    ~Memory();

    string displayPost() const override;
    Post* getOriginalPost() const;
};

#endif // MEMORY_H
