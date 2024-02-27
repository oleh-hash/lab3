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

    bool operator=(const Point& other) {
        x = other.x;
        y = other.y;
    }

    static bool compare_by_angle(const Point &p1, const Point &p2, const Point &reference) {
        // Calculate angles with respect to the reference point
        float angle1 = atan2(p1.y + reference.y, p1.x + reference.x);
        float angle2 = atan2(p2.y + reference.y, p2.x + reference.x);

        // Compare angles
        if (angle1 != angle2) {
            return angle1 < angle2;
        }

        // If angles are the same, compare distances
        float dist1 = (p1.x - reference.x) * (p1.x - reference.x) + (p1.y - reference.y) * (p1.y - reference.y);
        float dist2 = (p2.x - reference.x) * (p2.x - reference.x) + (p2.y - reference.y) * (p2.y - reference.y);
        return dist1 > dist2;
    }
};

Point distance(Point p1, Point p2){
    Point new_point;
    new_point.x = p1.x - p2.x;
    new_point.y = p1.y - p2.y;
    return new_point;
}

int orientation(Point p1, Point p2, Point p3){
    Point delta1, delta2;
    delta1 = distance(p2, p1);
    delta2 = distance(p3, p2);
    int rotation = delta2.y * delta1.x - delta2.x * delta1.y;

    if (rotation > 0) return 1;
    if (rotation == 0) return -1;
    else return 0;
}

float line_to_point_distance(Point p1, Point p2, Point p3){
    float A,B,C;
    A = p2.y - p1.y;
    B = p1.x - p2.x;
    C = - p1.x * A - p1.y * B;
    return fabs(A*p3.x + B*p3.y + C) / sqrt(A*A + B*B);
}


std::vector<Point> simple_hull(std::vector<Point> points) {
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
    for(int i = 0; i < points.size(); i++){
        if(reference.y > points[i].y) {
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
        if (!orientation(*(hull_points.end() - 2), *(hull_points.end()-1), points[i])){
            hull_points.erase(hull_points.end() - 1);
            i--;
        } else hull_points.push_back(points[i]);
    }


    return hull_points;
}

std::pair<std::vector<Point>, Point> add_triangle(Point first_point, Point last_point, std::vector<Point> points){
    std::vector<Point> top_points;
    for (Point test_point : points){
        if (orientation(first_point, last_point, test_point) == 0){
            top_points.push_back(test_point);
        }
    }

    std::vector<Point> to_hull;
    if(top_points.empty()){
        to_hull.push_back(first_point);
        std::pair<std::vector<Point>, Point> output(to_hull, last_point);
        return output;
    }
    Point furthest_point = top_points[0];
    float furthest_distance = line_to_point_distance(first_point, last_point, furthest_point);
    for (Point current_point : top_points){
        float current_distance = line_to_point_distance(first_point, last_point, current_point);
        if (current_distance > furthest_distance) {
            furthest_distance = current_distance;
            furthest_point = current_point;
        }
    }

    std::pair<std::vector<Point>, Point> returned_info = add_triangle(first_point, furthest_point, top_points);
    to_hull.reserve(returned_info.first.size());
    to_hull.insert(to_hull.end(), returned_info.first.begin(), returned_info.first.end());
    returned_info = add_triangle(returned_info.second, last_point, points);
    to_hull.reserve(returned_info.first.size());
    to_hull.insert(to_hull.end(), returned_info.first.begin(), returned_info.first.end());

    return {to_hull, {0,0}};
}

std::vector<Point> Triangle(std::vector<Point> points){
    Point lowest = points[0], biggest = points[0];
    for (Point i : points) {
        if (i.x > biggest.x) biggest = i;
        if (i.x < lowest.x) lowest = i;
    }
    std::vector<Point> hull_points;
    hull_points = add_triangle(lowest, biggest, points).first;
    std::vector<Point> second_half = add_triangle(biggest, lowest, points).first;
    hull_points.reserve(second_half.size());
    hull_points.insert(hull_points.end(), second_half.begin(), second_half.end());
    return hull_points;
}

int main() {
    // Create a window
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Points Array Example");
    window.setFramerateLimit(30);


    std::vector<Point> points = {
            {10.0f, 100.0f},
            {100.0f, 100.0f},
            {10.0f,  10.0f},
            {10.0f,  500.0f},
            {500.0f, 10.0f},
            {200.0f, 200.0f},
            {500.0f, 500.0f},
            {700.0f, 200.0f},
            {300.0f, 400.0f}
    };

//    std::vector<Point> top_points;
//    for (Point test_point : points){
//        if (orientation(points[1], points[0], test_point) == 0){
//            top_points.push_back(test_point);
//        }
//    }
//
//    for (Point test_point : top_points){
//        std::cout << test_point.x << ' ' << test_point.y << std::endl;
//    }

    std::vector<Point> hull_points;
//    hull_points = simple_hull(points);
//    hull_points = Graham(points);
    hull_points = Triangle(points);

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

//int main() {
//    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Animated Sine Waves");
//
//    sf::VertexArray sineWave(sf::LineStrip, 1000);
//    sf::VertexArray sineWave2(sf::LineStrip, 1000);
//
//    sf::CircleShape circle(20);
//    circle.setPosition(100.0f, 100.0f);
//    int red = 0, green = 255;
//    sf::Color color(red, green, 0);
//    circle.setFillColor(color);
//
//
//    sf::Time timer = sf::seconds(3);
//
//    sf::Clock clock;
//
//    float amplitude = 0.5f;
//    float frequency = 10.0f;
//    float waveWidth = 2.0f;
//    int reverse = 1;
//
//    while (window.isOpen()) {
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed)
//                window.close();
//        }
//
//        window.clear();
//
//        // Calculate and update the sine wave points
//        for (int i = 0; i < 1000; ++i) {
//            float x = i;
//            float y = 300.0f + amplitude * std::sin(x / frequency) * waveWidth;
//            sineWave[i].position = sf::Vector2f(x, y);
//            sineWave[i].color = sf::Color::Blue;
//
//            float x2 = i;
//            float y2 = 300.0f + amplitude * std::sin(x2 / frequency) * waveWidth * (-1);
//            sineWave2[i].position = sf::Vector2f(x2, y2);
//            sineWave2[i].color = sf::Color::Green;
//
//        }
//        // Update of the game
//
//        sf::Time elapsed = clock.getElapsedTime();
//
//        if (elapsed >= timer){
//            reverse *= -1;
//
//            int tmp = red;
//            red = green;
//            green = tmp;
//            color.r = red;
//            color.g = green;
//            circle.setFillColor(color);
//
//            clock.restart();
//        }
//
//        // Increase the wave width for the next frame
//        waveWidth += 0.01f * reverse;
//
//        // Draw the pre-calculated sine wave
//        window.draw(sineWave);
//        window.draw(sineWave2);
//        window.draw(circle);
//
//        window.display();
//    }
//
//    return 0;
//}
