#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>
#include <asio.hpp>
#define ASIO_STANDALONE

#include <cmath>
#include <cstdlib>
#include <deque>
#include <utility>
#include <vector>

typedef std::pair<int, int> pii;
typedef std::pair<float, float> pff ;

class S_tron{
    float length = 100;
    float growth = 1;
    float speed = 1;
    std::deque<pff> vertices = {{-length,300},{0,300}};
    pff velosity = {speed,0};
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
        pff tail_vec = {vertices[1].first - vertices[0].first, vertices[1].second - vertices[0].second};
        float mag = std::fabs(tail_vec.first - tail_vec.second);
        tail_vec = {tail_vec.first/mag, tail_vec.second/mag};
        vertices[0] = {vertices[0].first + tail_vec.first*(speed-growth), vertices[0].second + tail_vec.second*(speed-growth)};
        growth = 0;
        pff tail_vec1 = {vertices[1].first - vertices[0].first, vertices[1].second - vertices[0].second};
        float mag1 = std::fabs(tail_vec1.first - tail_vec1.second);
        if(mag1 == 0){
            vertices.pop_front();
            return 0;
        }
        tail_vec1 = {tail_vec1.first/mag1, tail_vec1.second/mag1};
        if(tail_vec != tail_vec1){
            vertices.pop_front();
            return 0;
        }
        vertices.back() = {vertices.back().first+velosity.first, vertices.back().second+velosity.second};
        return 0;
    }
};

int main(){
    std::vector<int> socks;

}