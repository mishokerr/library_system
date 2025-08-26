// g++ Users.cpp -std=c++17   -I/usr/local/mysql-connector-c++/include/jdbc -L/usr/local/mysql-connector-c++/lib64  -lmysqlcppconn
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

class Users
{
private:

    string telephone;
    string name;
    string email;
    int userid;

public:
   
    Users(string telephone, string name, string email)
    {
        if (telephone.empty())
        {
            throw invalid_argument("Error: Telephone cannot be empty.");
        }
        if (telephone.length() != 10)
        {
            throw invalid_argument("Error: incorrect Telephone length");
        }
        //oshte validation za telephone
        this->telephone = telephone;
        if (name.empty())
        {
            throw invalid_argument("Error: Name cannot be empty.");
        }
        this->name = name;
    
        if (email.empty())
        {
            throw invalid_argument("Error: Email cannot be empty.");
        }
        // oshte validation za email
        this->email = email;
    }
    string getname() const
    {
        return name;
    }
    
    void createRecord()
    {
        ConnectionManager *instance = ConnectionManager::getInstance();
        sql::Connection *con = instance->getConnection();
        sql::PreparedStatement *pstmt = nullptr;
        sql::ResultSet *res = nullptr;
        sql::Statement *stmt = nullptr;

        try
        {
            con->setSchema("library");
            // injection!
            pstmt = con->prepareStatement("INSERT INTO users (Telephone, Name, Email) VALUES ('" + telephone + "', '" + name + "', " + ", '" + email + "');");
            pstmt->executeUpdate();

            stmt = con->createStatement();
            res = stmt->executeQuery("SELECT LAST_INSERT_ID()");

            if (res->next())
            {
                userid = res->getInt(1);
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
            //?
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
    void updateRecordname()
    {
        ConnectionManager *instance = ConnectionManager::getInstance();
        sql::Connection *con = instance->getConnection();
        sql::PreparedStatement *pstmt = nullptr;

        try
        {
            con->setSchema("library");
            pstmt = con->prepareStatement("UPDATE users SET Name = '" + name + "' WHERE userid = " + to_string(userid));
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
            pstmt = con->prepareStatement("DELETE FROM users WHERE userid = " + to_string(userid));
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
    void setname(string name)
    {
        if (name.empty())
        {
            throw invalid_argument("Error: Name cannot be empty.");
        }
        this->name = name;
        updateRecordname();
    }
    int returnuserid() const
    {
        return userid;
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
        res = stmt->executeQuery("SELECT * FROM users");

        while (res->next())
        {
            string tel = res->getString("Telephone");
            string name = res->getString("Name");
            string email = res->getString("Email");
            int userid = res->getInt("userid");

            cout << "Name: " << name << ", Telephone: " << tel << ", Email: " << email << ", UserId: " << userid << endl;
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

class UserUtils
{
private:
    static UserUtils *instance;
    UserUtils() {}

public:
    static UserUtils *getInstance()
    {
        if (instance == nullptr)
        {
            instance = new UserUtils();
        }
        return instance;
    }

    void deleteRecordbyUserId(int userid)
    {
        ConnectionManager *instance = ConnectionManager::getInstance();
        sql::Connection *con = instance->getConnection();
        sql::PreparedStatement *pstmt = nullptr;
        try
        {
            con->setSchema("library");
            pstmt = con->prepareStatement("DELETE FROM users WHERE userid = " + to_string(userid));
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
UserUtils *UserUtils::instance = nullptr;

int main()
{
    // Users myuser("1234567890", "Alice Johnson", "alice@example.com");
    UserUtils *instance = UserUtils::getInstance();

    // unit test!

    showtable();
    return 0;
}