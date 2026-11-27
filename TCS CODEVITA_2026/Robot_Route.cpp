
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;
struct State{
    int row,col,battery,pickedUp,sanitized,coldClock,timeElapsed;
};
struct Item{
    int dist;
    State st;
    bool operator>(const Item& other)const{
        return dist>other.dist;
    }
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int rows,cols,maxBattery,maxTime;
    if(!(cin>>rows>>cols>>maxBattery>>maxTime))return 0;
    vector<string>grid(rows);
    int startRow=-1,startCol=-1;
    for (int row=0;row<rows;++row){
        cin>>grid[row];
        for(int col=0;col<cols;++col){
            if(grid[row][col]=='S'){
                startRow=row;
                startCol=col;
            }
        }
    }
    const int INF=1e9;
    int totalStates=rows*cols*(maxBattery+1)*2*2*2*(maxTime+1);
    vector<int>dist(totalStates,INF);
    auto getIndex = [&](int row,int col,int battery,int picked,int sanitized,int parity,int clock)->int{
        return((((((row*cols+col)*(maxBattery+1)+battery)*2+picked)*2+sanitized)*2+parity)*(maxTime+1)+clock);
    };
    priority_queue<Item,vector<Item>,greater<Item>>pq;
    State start{startRow,startCol,maxBattery,0,0,0,0};
    dist[getIndex(startRow,startCol,maxBattery,0,0,0,0)]=0;
    pq.push({0,start});
    int rowMove[4]= {-1,1,0,0};
    int colMove[4]={0,0,-1,1};
    int answer=-1;
    while (!pq.empty()){
        auto current = pq.top();
        pq.pop();
        int currentDist=current.dist;
        State currentState=current.st;
        int parity=currentState.timeElapsed & 1,currentIndex=getIndex(currentState.row,currentState.col,currentState.battery,currentState.pickedUp,currentState.sanitized,parity,currentState.coldClock);
        if(currentDist>dist[currentIndex])continue;
        if(currentState.pickedUp==1&&currentState.sanitized==1&&grid[currentState.row][currentState.col]=='D'){
            answer=currentDist;
            break;
        }
        auto tryPush=[&](State nextState,int nextDist){
            if(nextState.pickedUp==1&&nextState.coldClock>maxTime)return;
            int nextParity=nextDist & 1,nextIndex=getIndex(nextState.row,nextState.col,nextState.battery,nextState.pickedUp,nextState.sanitized,nextParity,nextState.coldClock);
            if(nextDist<dist[nextIndex]){
                dist[nextIndex]=nextDist;
                pq.push({nextDist,nextState});
            }
        };
        {
            int nextTime=currentState.timeElapsed+1,nextClock=(currentState.pickedUp==1)?(currentState.coldClock+1) : 0;
            State nextState{currentState.row, currentState.col, currentState.battery, currentState.pickedUp, currentState.sanitized, nextClock, nextTime};
            tryPush(nextState, nextTime);
        }
        if(grid[currentState.row][currentState.col]=='C'){
            int nextTime=currentState.timeElapsed +1,nextClock=(currentState.pickedUp==1)?(currentState.coldClock+1):0;
            State nextState{currentState.row, currentState.col, maxBattery, currentState.pickedUp, currentState.sanitized, nextClock, nextTime};
            tryPush(nextState,nextTime);
        }
        for(int direction=0;direction<4;++direction){
            int nextRow=currentState.row +rowMove[direction],nextCol=currentState.col+colMove[direction];
            if(nextRow<0||nextRow>=rows||nextCol<0||nextCol>=cols)continue;
            char cell=grid[nextRow][nextCol];
            if(cell=='#')continue;
            if(currentState.pickedUp==1&&cell=='W')continue;
            if(currentState.pickedUp== 1&&cell=='D'&&currentState.sanitized==0)continue;
            if(cell == 'G' && (currentState.timeElapsed % 2 != 0))continue;
            int duration=(cell=='X')?2:1,batteryCost=(cell=='W')?2:1;
            if (currentState.battery < batteryCost)continue;
            int nextBattery=currentState.battery - batteryCost,nextTime = currentState.timeElapsed + duration,nextPicked = currentState.pickedUp,nextSanitized = currentState.sanitized,nextClock=currentState.coldClock;
            if(currentState.pickedUp==0){
                if(cell=='P'){
                    nextPicked=1;
                    nextClock=0;
                    nextSanitized=0;
                }
            } 
            else{
                nextClock=currentState.coldClock+duration;
                if(nextClock>maxTime)continue;
                if(cell=='H'){
                    nextSanitized=1;
                }
            }
            State nextState{nextRow,nextCol,nextBattery,nextPicked,nextSanitized,nextClock,nextTime};
            tryPush(nextState,nextTime);
        }
    }
    cout<<answer;
    return 0;
}