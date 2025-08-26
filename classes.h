#ifndef CLASSES_H
#define CLASSES_H

#include <string>
#include <stdexcept>
#include <cppconn/connection.h>

class ConnectionManager {
private:
    static ConnectionManager* instance;
    sql::Driver* driver;
    sql::Connection* con;

    const std::string db_user;
    const std::string db_host;
    const std::string db_port;
    const std::string db_pass;

    ConnectionManager();
public:
    static ConnectionManager* getInstance();
    sql::Connection* getConnection();
};

class Books {
private:
    std::string isbn;
    std::string author;
    double price;
    std::string category;
    std::string cond;
    std::string targetAudience;
    int pageCount;
    std::string releaseYear;
    int bookid;

public:
    Books(std::string isbn);
    Books(std::string isbn, std::string author, double price, std::string releaseYear,
          std::string category, std::string cond, std::string targetAudience, int pageCount);

    std::string getisbn() const;
    void setisbn(std::string isbn);
    void set_isbn(std::string isbn);
    int returnbookid() const;

    void createRecord();
    void updateRecordisbn();
    void deleteRecord();
};

class BookUtils {
private:
    static BookUtils* instance;
    BookUtils();

public:
    static BookUtils* getInstance();
    void deleteRecordbyBookId(int bookid);
};

void showtable();

#endif
