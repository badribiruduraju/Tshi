#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Vector2.hpp>
#include <cstdlib>
#include <deque>
#include <utility>
#include <vector>

typedef std::pair<int, int> pii;

sf::RectangleShape makeThickLine(sf::Vector2f p1, sf::Vector2f p2, float thickness, sf::Color color)
{
    sf::Vector2f delta = p2 - p1;
    if (delta.lengthSquared() == 0.f)
        return sf::RectangleShape();

    sf::RectangleShape line({delta.length(), thickness});
    line.setOrigin({0.f, thickness / 2.f}); // centers thickness on the endpoints
    line.setPosition(p1);
    line.setRotation(delta.angle());
    line.setFillColor(color);
    return line;
}

class tron{
    float length = 100;
    float growth = 1;
    float speed = 1;
    std::deque<sf::Vector2f> vertices = {{-length,300},{0,300}};
    sf::Vector2f velosity = {speed,0};
    const std::vector<pii> dirs = {{1,0},{0,1},{-1,0},{0,-1}};
    int direction = 0;
public:
    int turn(int t){
        if(vertices[vertices.size()-2] != vertices[vertices.size()-1]){
            vertices.push_back(vertices.back());
        }
        if(abs(direction-t)!=2) direction = t;
        velosity = {dirs[direction].first*speed, dirs[direction].second*speed};
        return 0;
    }
    int grow(int l){
        if(length + l <= 0.0f) return 0;
        growth = l;
        length += l;
        return 0;
    }
    int nxt(){
        sf::Vector2f tail_vec = vertices[1] - vertices[0];
        float mag = tail_vec.length();
        tail_vec = tail_vec/mag;
        vertices[0] = vertices[0] + tail_vec*(speed-growth);
        growth = 0;
        sf::Vector2f tail_vec1 = vertices[1] - vertices[0];
        float mag1 = tail_vec1.length();
        if(mag1 == 0){
            vertices.pop_front();
            return 0;
        }
        tail_vec1 = tail_vec1/mag1;
        if(tail_vec != tail_vec1){
            vertices.pop_front();
            return 0;
        }
        vertices.back() = vertices.back()+velosity;
        return 0;
    }
    int maketron(sf::RenderTarget &target){
        for(int i = 0; i < vertices.size()-1; i++){
            target.draw(makeThickLine(vertices[i], vertices[i+1], 2, sf::Color::White));
        }
        return 0;
    }
};

int main()
{
    // Create the main window
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML window");
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    tron player1;
    // Start the game loop
    while (window.isOpen())
    {
        // Process events
        while (const std::optional event = window.pollEvent())
        {
            // Close window: exit
            if (event->is<sf::Event::Closed>())
                window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()){
                if (key->code == sf::Keyboard::Key::Right) player1.turn(0);
                if (key->code == sf::Keyboard::Key::Up)  player1.turn(3);
                if (key->code == sf::Keyboard::Key::Left) player1.turn(2);
                if (key->code == sf::Keyboard::Key::Down)  player1.turn(1);
                if (key->code == sf::Keyboard::Key::Num1)  player1.grow(10);
                if (key->code == sf::Keyboard::Key::Num2)  player1.grow(-10);
            }
        }

        player1.nxt();
        // Clear screen
        window.clear();
        player1.maketron(window);
        // Update the window
        window.display();
    }
}