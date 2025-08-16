#include <iostream>
#include <stdexcept>
#include <jdbc/mysql_driver.h>
#include <jdbc/cppconn/connection.h>
#include <jdbc/cppconn/statement.h>
#include <jdbc/cppconn/resultset.h>
#include <jdbc/cppconn/exception.h>

int main() {

try {
     sql::Driver *driver = get_driver_instance();

     std::unique_ptr<sql::Connection> con(
            driver->connect("tcp://127.0.0.1:3306", "root", "")
        );

      con->setSchema("test");
      std::unique_ptr<sql::Statement> stmt(con->createStatement());

        stmt->execute("CREATE TABLE IF NOT EXISTS sample(id INT PRIMARY KEY, name VARCHAR(50))");
        stmt->execute("INSERT INTO sample VALUES(4, 'Hello MySQL, it rocks again!')");


         std::unique_ptr<sql::ResultSet> res(stmt->executeQuery("SELECT * FROM sample"));
        while (res->next()) {
            std::cout << res->getInt("id") << " - " << res->getString("name") << std::endl;
        }


}catch (const sql::SQLException &e) {
 std::cerr << "MySQL error: " << e.what() << std::endl;
} 


return 0;
   
}
