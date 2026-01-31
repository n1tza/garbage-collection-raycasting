#include "mysql_connection.h"
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <any>

#include "config/config.h"

class Point {
private:
    double x, y;
public:
    Point() {}

    Point(double x, double y) {
        this -> x = x;
        this -> y = y;
    }

    void setX(double x) {
        this -> x = x;
    }

    double getX() {
        return x;
    }
    
    void setY(double y) {
        this -> y = y;
    }

    double getY() {
        return y;
    }
};

class Polygon {
private:
    std::vector<Point> points;
public:
    Polygon() {}

    Polygon(std::vector<Point> points) {
        this -> points = points;
    }

    Polygon(const Polygon& other) {
        points = other.points;
    }

    void addPoint(Point x) {
        points.push_back(x);
    }

    Point getNthPoint(int n) {
        if (n < 0 || n >= points.size())
            throw "Error: Requested point index outside of existing polygon";
        return points[n];
    }

    int getSize() {
        return points.size();
    }

    bool isInPolygon(Point p) {
        int pointNumber = getSize();
        bool containsPoint = false;
        Point previousPoint = getNthPoint(pointNumber - 1);
        for(int i = 0; i < pointNumber; ++ i) {
            Point currentPoint = getNthPoint(i);
            if ((currentPoint.getY() > p.getY()) != (previousPoint.getY() > p.getY())
                && p.getX() < (currentPoint.getX() - previousPoint.getX())
                    / (currentPoint.getY() - previousPoint.getY())
                    * (p.getY() - previousPoint.getY()) + previousPoint.getX())
            {
                containsPoint = !containsPoint;
                //std::cout << "Crossed Line (" << previousPoint.getX() << ", " << previousPoint.getY() << ") - (" << currentPoint.getX() << ", " << currentPoint.getY() << ") \n";
            }
            previousPoint = currentPoint;
        }
        return containsPoint;
    }  
};

std::vector<Point> parseJSON(std::string line)
{
    int pos = 1;       // [
    std::vector<Point> points;
    //std::cout<< line << '\n';
    while(pos < line.size()) {
        ++pos;         // [
        //std::cout << "x starts at: " << pos << '\n';
        double x = std::any_cast<double>(readNumber(line, pos));
        ++pos;         // ,
        skipSpaces(line, pos);
        //std::cout << "y starts at: " << pos << '\n';
        double y = std::any_cast<double>(readNumber(line, pos));
        ++pos;         // ]
        points.push_back(Point(x, y));
        if(line[pos] == ']')
            break;
        else {
            ++pos;
            skipSpaces(line, pos);
        }
            
    }
    return points;
}

int main() {
    readConfigFile();

    try {
        sql::Driver* driver = get_driver_instance();

        std::string db_address = 
            std::any_cast<std::string>(configData["server"]) + ":" +
            std::to_string(std::any_cast<int>(configData["port"]));

        std::unique_ptr<sql::Connection> con(
            driver->connect(
                db_address,
                std::any_cast<std::string>(configData["username"]),
                std::any_cast<std::string>(configData["password"]))
        );

        con->setSchema(std::any_cast<std::string>(configData["schema"]));

        std::cout << "INFO: Connection to Database successful.\n";

        std::unique_ptr<sql::PreparedStatement> stmt(
            con->prepareStatement("SELECT id, x, y FROM query_points")
        );

        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery());
        
        std::vector< std::pair<int, Point> > points;

        while(res -> next())
        {
            points.push_back(
                std::make_pair(
                    res->getInt("id"),
                    Point(
                        res->getDouble("x"),
                        res->getDouble("y")
                    )
                )
            );
        }
        std::cout << points.size() << '\n';
        for(int i = 0; i < points.size(); ++ i) {
            std::cout << points[i].second.getX() << ' ' << points[i].second.getY() <<'\n';
        }

        stmt.reset(con->prepareStatement("SELECT id, points from polygons"));
        res.reset(stmt->executeQuery());
        
        std::vector<std::pair<int, Polygon> > polygons;
        while(res -> next())
        {
            polygons.push_back(
                std::make_pair (
                    res->getInt("id"),
                    Polygon(
                        parseJSON(
                            res->getString("points")
                        )
                    )
                )
            );
        }
        std::cout << polygons.size() << '\n';
        for(int i = 0; i < polygons.size(); ++ i) {
            std::cout << polygons[i].first << ": \n";
            for(int j = 0; j < polygons[i].second.getSize(); ++ j) {
                std::cout << "x: " << polygons[i].second.getNthPoint(j).getX() << ", y: " << polygons[i].second.getNthPoint(j).getY() << '\n';
            }
            std::cout<<'\n';
        }


        for(auto pct: points) {
            for(auto poly: polygons) {
                if(poly.second.isInPolygon(pct.second))
                {
                    std::cout << "Point with id " << pct.first << " is in polygon with id " << poly.first << '\n';
                }
            }
        }
    } 
    catch (sql::SQLException& e) {
        std::cerr << "SQL Error:" << e.what() <<'\n';
        std::cerr << "Error code:" << e.getErrorCode() <<'\n';
        std::cerr << "SQL State:" << e.getSQLState() <<'\n';
        return 1;
    }
    return 0;
}