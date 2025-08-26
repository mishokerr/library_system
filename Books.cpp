// g++ Books.cpp -std=c++17   -I/usr/local/mysql-connector-c++/include/jdbc -L/usr/local/mysql-connector-c++/lib64  -lmysqlcppconn
#include <iostream>
#include <stdexcept>
#include <string>

#include "mysql_connection.h"
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>

using namespace std;
class ConnectionManager
{
private:
    static ConnectionManager *instance;

    sql::Driver *driver;
    sql::Connection *con;

    static const string db_user = "root";
    static const string db_host = "127.0.0.1";
    static const string db_port = "3306";
    static const string db_pass = "123456";

    ConnectionManager()
    {
        driver = get_driver_instance();
        con = driver->connect("tcp://" + db_host + ":" + db_port, db_user, db_pass);
    }

public:
    static ConnectionManager *getInstance()
    {
        if (instance == nullptr)
        {
            instance = new ConnectionManager();
        }
        return instance;
    }
    void releaseCon()
    {
        // kak con se osvobojdava
    }


    sql::Connection *getConnection()
    {
        return con;
    }
};

class Books
{
private:
    string isbn;
    string author;
    double price;
    string category;
    string cond;
    string targetAudience;
    int pageCount;
    string releaseYear;
    int bookid;

public:
    Books(string isbn)
    {
        if (isbn.empty())
        {
            throw invalid_argument("Error: ISBN cannot be empty.");
        }
        if (isbn.length() != 10 and isbn.length() != 13)
        {
            throw invalid_argument("Error: incorrect ISBN length");
        }
        this->isbn = isbn;
    }
    Books(string isbn, string author, double price, string releaseYear, string category, string cond, string targetAudience, int pageCount)
    {
        if (isbn.empty())
        {
            throw invalid_argument("Error: ISBN cannot be empty.");
        }
        if (isbn.length() != 10 and isbn.length() != 13)
        {
            throw invalid_argument("Error: incorrect ISBN length");
        }
        this->isbn = isbn;
        if (author.empty())
        {
            throw invalid_argument("Error: author cannot be empty.");
        }
        this->author = author;
        if (price <= 0)
        {
            throw invalid_argument("Error: price must be greater than 0.");
        }
        this->price = price;
        if (releaseYear.length() != 4 || stoi(releaseYear) < 1000 || stoi(releaseYear) > 9999)
        {
            throw invalid_argument("Error: incorrect release yeer.");
        }
        this->releaseYear = releaseYear;
        if (category.empty())
        {
            throw invalid_argument("Error: category cannot be empty.");
        }
        this->category = category;
        if (cond.empty())
        {
            throw invalid_argument("Error: condition cannot be empty.");
        }
        this->cond = cond;
        if (targetAudience.empty())
        {
            throw invalid_argument("Error: target Audience cannot be empty.");
        }
        this->targetAudience = targetAudience;
        if (pageCount <= 0)
        {
            throw invalid_argument("Error: page Count must be greater than 0.");
        }
        this->pageCount = pageCount;
    }
    string getisbn() const
    {
        return isbn;
    }
    void createRecord()
    {


        // class za tezi da se destructna SqlCleaner




        ConnectionManager *instance = ConnectionManager::getInstance();
        sql::Connection *con = instance->getConnection();
        sql::PreparedStatement *pstmt = nullptr;
        sql::ResultSet *res = nullptr;
        sql::Statement *stmt = nullptr;

        Address *stmtaddress = stmt

        try
        {
            con->setSchema("library");
            // injection!
            pstmt = con->prepareStatement("INSERT INTO books (ISBN, Author, Price, ReleaseYear, Category, Cond, TargetAudience, PageCount) VALUES ('" + isbn + "', '" + author + "', " + to_string(price) + ", " + releaseYear + ", '" + category + "', '" + cond + "', '" + targetAudience + "', " + to_string(pageCount) + ");");
            pstmt->executeUpdate();

            stmt = con->createStatement();
            res = stmt->executeQuery("SELECT LAST_INSERT_ID()");

            if (res->next())
            {
                bookid = res->getInt(1);
            }
        }


        catch (sql::SQLException &e)
        {
            cout << "# ERR: SQLException in " << __FILE__;
            cout << " (" << __FUNCTION__ << ") on line " << __LINE__ << endl;
            cout << "# ERR: " << e.what();
            cout << " (MySQL error code: " << e.getErrorCode();
            cout << ", SQLState: " << e.getSQLState() << " )" << endl;
        }
        catch (...)
        {

        }
        if (res)
        {
            delete res;
        }
        if (stmt)
        {
            delete stmt;
        }
        if (pstmt)
        {
            delete pstmt;
        }

    }
    void updateRecordisbn()
    {
        ConnectionManager *instance = ConnectionManager::getInstance();
        sql::Connection *con = instance->getConnection();
        sql::PreparedStatement *pstmt = nullptr;

        try
        {
            con->setSchema("library");
            pstmt = con->prepareStatement("UPDATE books SET ISBN = '" + isbn + "' WHERE bookid = " + to_string(bookid));
            pstmt->executeUpdate();
        }
        catch (sql::SQLException &e)
        {
            cout << "# ERR: SQLException in " << __FILE__;
            cout << " (" << __FUNCTION__ << ") on line " << __LINE__ << endl;
            cout << "# ERR: " << e.what();
            cout << " (MySQL error code: " << e.getErrorCode();
            cout << ", SQLState: " << e.getSQLState() << " )" << endl;
        }
        catch (...)
        {

        }

        if (pstmt)
        {
            delete pstmt;
        }
    }
    void deleteRecord()
    {
        ConnectionManager *instance = ConnectionManager::getInstance();
        sql::Connection *con = instance->getConnection();
        sql::PreparedStatement *pstmt = nullptr;
        sql::ResultSet *res = nullptr;
        sql::Statement *stmt = nullptr;

        try
        {
            con->setSchema("library");
            pstmt = con->prepareStatement("DELETE FROM books WHERE bookid = " + to_string(bookid));
            pstmt->executeUpdate();
        }
        catch (sql::SQLException &e)
        {
            cout << "# ERR: SQLException in " << __FILE__;
            cout << " (" << __FUNCTION__ << ") on line " << __LINE__ << endl;
            cout << "# ERR: " << e.what();
            cout << " (MySQL error code: " << e.getErrorCode();
            cout << ", SQLState: " << e.getSQLState() << " )" << endl;
        }
        catch (...)
        {
        }

        if (pstmt)
        {
            delete pstmt;
        }
    }
    void set_isbn(string isbn)
    {
        if (isbn.empty())
        {
            throw invalid_argument("Error: ISBN cannot be empty.");
        }
        if (isbn.length() != 10 && isbn.length() != 13)
        {
            throw invalid_argument("Error: incorrect ISBN length.");
        }
        this->isbn = isbn;
        updateRecordisbn();
    }
    int returnbookid() const
    {
        return bookid;
    }
};
void showtable()
{
    ConnectionManager *instance = ConnectionManager::getInstance();
    sql::Connection *con = instance->getConnection();
    sql::ResultSet *res = nullptr;
    sql::Statement *stmt = nullptr;
    try
    {
        con->setSchema("library");
        stmt = con->createStatement();
        res = stmt->executeQuery("SELECT * FROM books");

        while (res->next())
        {
            string isbn = res->getString("ISBN");
            string author = res->getString("Author");
            double price = res->getDouble("Price");
            string category = res->getString("Category");
            string cond = res->getString("Cond");
            string targetAudience = res->getString("TargetAudience");
            int pageCount = res->getInt("PageCount");
            string releaseYear = res->getString("ReleaseYear");
            int bookid = res->getInt("bookid");

            cout << "ISBN: " << isbn << ", Author: " << author << ", Price: " << price << ", Category: " << category << ", Condition: " << cond << ", Target Audience: " << targetAudience << ", Page Count: " << pageCount << ", Release Year: " << releaseYear << ", BookID: " << bookid << endl;
        }
    }
    catch (sql::SQLException &e)
    {
        cout << "# ERR: SQLException in " << __FILE__;
        cout << " (" << __FUNCTION__ << ") on line " << __LINE__ << endl;
        cout << "# ERR: " << e.what();
        cout << " (MySQL error code: " << e.getErrorCode();
        cout << ", SQLState: " << e.getSQLState() << " )" << endl;
    }
    catch (...)
    {
    }

    if (res)
    {
        delete res;
    }
    if (stmt)
    {
        delete stmt;
    }
}

class BookUtils
{
private:
    static BookUtils *instance;
    BookUtils() {}

public:
    static BookUtils *getInstance()
    {
        if (instance == nullptr)
        {
            instance = new BookUtils();
        }
        return instance;
    }

    void deleteRecordbyBookId(int bookid, int arg2)
    {
        ConnectionManager *instance = ConnectionManager::getInstance();
        sql::Connection *con = instance->getConnection();
        sql::PreparedStatement *pstmt = nullptr;

        if (arg2)
        {
            dali broikata
        }

        try
        {
            con->setSchema("library");
            pstmt = con->prepareStatement("DELETE FROM books WHERE bookid = " + to_string(bookid));
            pstmt->executeUpdate();
            resultscount = //
        }
        catch (sql::SQLException &e)
        {
            cout << "# ERR: SQLException in " << __FILE__;
            cout << " (" << __FUNCTION__ << ") on line " << __LINE__ << endl;
            cout << "# ERR: " << e.what();
            cout << " (MySQL error code: " << e.getErrorCode();
            cout << ", SQLState: " << e.getSQLState() << " )" << endl;
        }
        // ne notificira ostanalite v steka!
        catch (...)
        {
            // notify others
        }

        if (pstmt)
        {
            delete pstmt;
        }
    }
};

ConnectionManager *ConnectionManager::instance = nullptr;
BookUtils *BookUtils::instance = nullptr;

int main()
{
    // Books myBook("978-3-16-148410-0", "John Smith", 29.99, "2024", "Fiction", "New", "Adult", 300);
    BookUtils *instance = BookUtils::getInstance();

    // unit test!

    int pagecount = 9;
    for (int i = 0; i < 100037; i++)
    {
        if (i % 1000 == 0)
        {
            cout << "TEST " << i << "/100037!" << endl;

            instance->deleteRecordbyBookId(pagecount, arg2);
        }
        else
        {
            instance->deleteRecordbyBookId(pagecount);
        }

        pagecount += 1;
    }
    cout << "Success!!!!!! " << pagecount;
    // test coverage
    showtable();
    return 0;
}



/* v otdelna nishka, naslednik na Thread?
class TimeoutTimer
{
    int timeout;

    // ukazatel kuv funkciq releaseCon ot Connection Manager callback(), kak se pravi tova;
public:
    TimeoutTimer(int timeout)
    {
        this->timeout = timeout;
        targettime = now + timeout;
        sleeptime = timeout;
        while (true)
        {
            std::this_thread::sleep_for(std::chrono::seconds(sleeptime));
            //v sluchai che sme viknali coonectiona toi shte uvelichi target time

            // proverqvam dali now < alarm time
            if (now > = targettime)
            {
                callback();
                break;
            }
            else
            {
                sleeptime = targettime - now;
            }
        }
    }
};
*/
// domashno: kak se pravi argumenti na funkcii da sa optional v c++ funkcii