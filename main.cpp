#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>

struct Point {
    float x, y;

    Point() : x(0), y(0) {}

    Point(float x_val, float y_val) : x(x_val), y(y_val) {}

    bool operator==(const Point &other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Point &other) const {
        return x != other.x || y != other.y;
    }

    bool operator=(const Point &other) {
        x = other.x;
        y = other.y;
    }

    bool angle_compare(Point p1, Point p2){

    }

    static bool compare_by_angle(const Point &p1, const Point &p2, const Point &reference) {
        // Calculate angles with respect to the reference point
        float angle1 = atan2(p1.y - reference.y, p1.x - reference.x);
        float angle2 = atan2(p2.y - reference.y, p2.x - reference.x);

        // Compare angles
        if (angle1 != angle2) {
            return angle1 < angle2;
        }

        // If angles are the same, compare distances
        float dist1 = fabs((p1.x - reference.x) * (p1.x - reference.x) + (p1.y - reference.y) * (p1.y - reference.y));
        float dist2 = fabs((p2.x - reference.x) * (p2.x - reference.x) + (p2.y - reference.y) * (p2.y - reference.y));
        return dist1 > dist2;
    }
};

Point distance(Point p1, Point p2) {
    Point new_point;
    new_point.x = p1.x - p2.x;
    new_point.y = p1.y - p2.y;
    return new_point;
}

int orientation(Point p1, Point p2, Point p3) {
    Point delta1, delta2;
    delta1 = distance(p2, p1);
    delta2 = distance(p3, p2);
    int rotation = delta2.y * delta1.x - delta2.x * delta1.y;

    if (rotation > 0) return 1;
    if (rotation == 0) return -1;
    else return 0;
}

float line_to_point_distance(Point p1, Point p2, Point p3) {
    float A, B, C;
    A = p2.y - p1.y;
    B = p1.x - p2.x;
    C = -p1.x * A - p1.y * B;
    return fabs(A * p3.x + B * p3.y + C) / sqrt(A * A + B * B);
}


std::vector<Point> Keil(std::vector<Point> points) {
    std::sort(points.begin(), points.end(), [](const Point &a, const Point &b) {
        if (a.y != b.y) return a.y < b.y;
        return a.x < b.x;
    });

    Point first_point = points[0];
    std::vector<Point> left_points = {first_point},
            right_points = {first_point};
    float left_x = left_points.back().x, right_x = right_points.back().x;
    bool right_updated = true, left_updated = true;
    float y_coordinate = first_point.y;

    Point left = first_point, right = first_point;
    for (int i = 0; i < points.size(); ++i) {
        while (y_coordinate == points[i].y && i < points.size()){
            if (points[i].x > left.x) left = points[i];
            if (points[i].x < right.x) right = points[i];
            i++;
        }

        left_points.push_back(left);
        right_points.push_back(right);
        if (i >= points.size()) break;

        y_coordinate = points[i].y;
        left = points[i], right = points[i];
    }



/*
    for (Point test_point : points) {

        if (y_coordinate == test_point.y) {



            if (test_point.x >= right_x) {
                if (right_updated){
                    right_points.back() = test_point;
                    right_x = test_point.x;
                } else {
                    right_points.push_back(test_point);
                    right_updated = true;
                }

            }
            if(test_point.x <= left_x) {
                if (left_updated){
                left_points.back() = test_point;
                left_x = test_point.x;
                } else {
                    left_points.push_back(test_point);
                    left_updated = true;
                }
            }
        } else {
            if (test_point.x >= first_point.x) {
                right_points.push_back(test_point);
                left_x = first_point.x;
                left_updated = false;
            }
            if (test_point.x <= first_point.x) {
                left_points.push_back(test_point);
                right_x = first_point.x;
                right_updated = false;
            }
            y_coordinate = test_point.y;
        }
    }
*/
    float last_y = left_points.back().y;
    bool left_or_right = false;
    if (right_points.back().y > last_y) {
        last_y = right_points.back().y;
        left_or_right = true;
    }
    Point missing_last;
    if (left_or_right) {
        missing_last = left_points.back();
        for (int i = points.size() - 1; i > 0; --i) {
            if (points[i].y != last_y) break;
            if (missing_last.x < points[i].x){
                missing_last = points[i];
            }
        }
    } else{
        missing_last = right_points.back();
        for (int i = points.size() - 1; i > 0; --i) {
            if (points[i].y != last_y) break;
            if (missing_last.x > points[i].x){
                missing_last = points[i];
            }
        }
    }

//    if (missing_last)
    for (int i = 2; i < left_points.size(); ++i) {
        if (orientation(left_points[i - 2], left_points[i - 1], left_points[i]) == 0) {
            left_points.erase(left_points.begin() + (i - 1));
            i--;
        }
    }
    std::vector<Point> hull_points = left_points;
    for (int i = 2; i < right_points.size(); ++i) {
        if (orientation(right_points[i - 2], right_points[i - 1], right_points[i]) == 0) {
            right_points.erase(right_points.begin() + (i - 1));
            i--;
        }
    }
    hull_points.reserve(right_points.size());
    std::reverse(right_points.begin(), right_points.end());

    if (right_points.front() == hull_points.back()){
        right_points.erase(right_points.begin());
    }
    if (right_points.back() == hull_points.front()){
        right_points.pop_back();
    }

    hull_points.insert(hull_points.end(), right_points.begin(), right_points.end());
    hull_points.push_back(first_point);

    return hull_points;
}

std::vector<Point> Jarvis(std::vector<Point> points) {
    // Sort the vector based on the x-coordinate
    std::sort(points.begin(), points.end(), [](const Point &a, const Point &b) {
        return a.x < b.x;
    });

    // Find the starting point
    Point starting_point(800, 0), starting_point_reserved;
    for (const Point &point: points) {
        if (starting_point.x > point.x) starting_point = point;
    }
    starting_point_reserved = starting_point;

    std::vector<Point> hull_points;


    // Find the points for the hull
    do {
        Point pending_point = points.back();
        int pos = points.size() - 1;
        if (pending_point == starting_point) {
            pending_point = points[points.size() - 2];
            pos = points.size() - 2;
        }

        Point delta_pending = distance(pending_point, starting_point);

        for (int i = points.size() - 1; i >= 0; i--) {
            Point next_point = points[i];
            if (next_point == pending_point || next_point == starting_point) continue;
            Point delta_next = distance(next_point, pending_point);

            int rotation = delta_pending.x * delta_next.y - delta_pending.y * delta_next.x;
            if (rotation > 0) {
                pending_point = next_point;
                delta_pending = distance(pending_point, starting_point);

                pos = i;
            }
        }
        hull_points.push_back(starting_point);
        points.erase(points.begin() + pos);
        starting_point = pending_point;
    } while (starting_point_reserved != starting_point);
    hull_points.push_back((starting_point));

    return hull_points;
}

std::vector<Point> Graham(std::vector<Point> points) {
    Point reference = points[0];
    int reference_pos = 0;
    for (int i = 0; i < points.size(); i++) {
        if (reference.y > points[i].y) {
            reference = points[i];
            reference_pos = i;
        }
    }

    points.erase(points.begin() + reference_pos);

    std::sort(points.begin(), points.end(), [&reference](const Point &p1, const Point &p2) {
        return Point::compare_by_angle(p1, p2, reference);
    });
    points.push_back(reference);

    std::vector<Point> hull_points;
    hull_points.push_back(reference);
    hull_points.push_back(points[0]);
    hull_points.push_back(points[1]);

    for (int i = 2; i < points.size(); ++i) {
        if (orientation(*(hull_points.end() - 2), *(hull_points.end() - 1), points[i]) == 0) {
            hull_points.erase(hull_points.end() - 1);
            i--;
        } else hull_points.push_back(points[i]);
    }


    return hull_points;
}


std::vector<Point> to_hull;

void add_triangle(Point first_point, Point last_point, std::vector<Point> points) {
    std::vector<Point> top_points;
    for (Point test_point: points) {
        if (orientation(first_point, last_point, test_point) == 0) {
            top_points.push_back(test_point);
        }
    }

    if (top_points.empty()) {
        to_hull.push_back(first_point);
        return;
    }
    Point furthest_point = top_points[0];
    float furthest_distance = line_to_point_distance(first_point, last_point, furthest_point);
    for (Point current_point: top_points) {
        float current_distance = line_to_point_distance(first_point, last_point, current_point);
        if (current_distance > furthest_distance) {
            furthest_distance = current_distance;
            furthest_point = current_point;
        }
    }

    add_triangle(first_point, furthest_point, top_points);
    add_triangle(furthest_point, last_point, top_points);
}

std::vector<Point> Triangle(std::vector<Point> points) {
    Point lowest = points[0], biggest = points[0];
    for (Point i: points) {
        if (i.x > biggest.x) biggest = i;
        if (i.x < lowest.x) lowest = i;
    }
    add_triangle(lowest, biggest, points);
    add_triangle(biggest, lowest, points);

    to_hull.push_back(lowest);

    return to_hull;
}

void Fortune(std::vector<Point> points) {
    float sweeping_line = 0;


}

int main() {
    // Create a window
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Points Array Example");
    window.setFramerateLimit(30);


    std::vector<Point> points = {
            {10.0f,  100.0f},
            {100.0f, 100.0f},
            {20.0f,  20.0f},
            {10.0f,  500.0f},
            {500.0f, 10.0f},
            {200.0f, 200.0f},
            {440.0f, 500.0f},
            {700.0f, 200.0f},
            {300.0f, 400.0f},
            {400.0f, 500.0f}
    };


    std::vector<Point> hull_points;
//    hull_points = Jarvis(points);
//    hull_points = Graham(points);
//    hull_points = Triangle(points);
    hull_points = Keil(points);

    sf::VertexArray hull(sf::LineStrip);
    hull.resize(hull_points.size());
    for (int i = 0; i < hull_points.size(); ++i) {
        sf::Vector2f step;
        step.x = hull_points[i].x;
        step.y = hull_points[i].y;
        hull[i] = step;
        hull[i].color = sf::Color::Green;
    }


    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();

        window.draw(hull);


        // Draw the points
        for (const Point &point: points) {
            float rad = 4;
            sf::Vector2f c(point.x - rad, point.y - rad);
            sf::CircleShape circle(rad); // Create a small circle at each point
            circle.setFillColor(sf::Color::Red);
            circle.setPosition(c);
            window.draw(circle);
        }

        window.display();
    }

    return 0;
}
