#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <cstdlib>
#include <deque>
#include <utility>
#include <vector>
#include <iostream>

typedef std::pair<int, int> pii;

sf::RectangleShape makeThickLine(sf::Vector2f p1, sf::Vector2f p2, float thickness, sf::Color color)
{
    sf::Vector2f delta = p2 - p1;
    if (delta.lengthSquared() == 0.f)
        return sf::RectangleShape(); //no line

    sf::RectangleShape line({delta.length(), thickness});
    line.setOrigin({0.f, thickness / 2.f});
    line.setPosition(p1);
    line.setRotation(delta.angle());
    line.setFillColor(color);
    return line;
}

class C_tron{
    float length = 100;
    float growth = 0;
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
    int collision_que(std::deque<sf::Vector2f> verts){
        for(int i = 0; i < verts.size()-1; i++){
            sf::Vector2f segm = (verts[i] - verts[i+1]);
            if(segm.length() == 0) continue;
            if(segm/segm.length() != velosity && segm/segm.length() != -velosity){
                if(segm.x == 0){
                    if((verts[i].y < vertices.back().y && vertices.back().y < verts[i+1].y) || (verts[i].y > vertices.back().y && vertices.back().y > verts[i+1].y)){
                        if((vertices.back().x <= verts[i].x && verts[i].x <= (vertices.back()+velosity).x) || (vertices.back().x >= verts[i].x && verts[i].x >= (vertices.back()+velosity).x)){
                            return 1;
                        }
                    }
                }
                if(segm.y == 0){
                    if((verts[i].x < vertices.back().x && vertices.back().x < verts[i+1].x) || (verts[i].x > vertices.back().x && vertices.back().x > verts[i+1].x)){
                        if((vertices.back().y <= verts[i].y && verts[i].y <= (vertices.back()+velosity).y) || (vertices.back().y >= verts[i].y && verts[i].y >= (vertices.back()+velosity).y)){
                            return 1;
                        }
                    }
                }
            }
            else{
                if(segm.x == 0){
                    if(vertices.back().x == verts[i].x){
                        if((verts[i].y < vertices.back().y && vertices.back().y < verts[i+1].y) || (verts[i].y > vertices.back().y && vertices.back().y > verts[i+1].y)){
                            return 1;
                        }
                    }
                }
                if(segm.y == 0){
                    if(vertices.back().y == verts[i].y){
                        if((verts[i].x < vertices.back().x && vertices.back().x < verts[i+1].x) || (verts[i].x > vertices.back().x && vertices.back().x > verts[i+1].x)){
                            return 1;
                        }
                    }
                }
            }
        }
        return 0;
    }
    int nxt(){
        if(vertices.size() == 0) return 0;
        if(collision_que(vertices)){
            std::cout << "BOOM!\n";
            vertices.clear();
            return 0;
        }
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
    int use_revive(){
        if(!vertices.empty()) return 0;
        length = 100;
        growth = 0;
        speed = 1;
        velosity = {speed,0};
        direction = 0;
        vertices.push_back({-length,300});
        vertices.push_back({0,300});
        return 0;
    }
    int maketron(sf::RenderTarget &target){
        if(vertices.size() == 0) return 0;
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
    window.setFramerateLimit(30);
    window.setKeyRepeatEnabled(false);
    C_tron player1;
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
                if (key->code == sf::Keyboard::Key::Num3) player1.use_revive();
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