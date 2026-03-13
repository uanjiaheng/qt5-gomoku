#ifndef GAMEMODEL_H
#define GAMEMODEL_H


#include <vector>

enum GameType
{
    MAN,//玩家对玩家
    AI
};//人际博弈模式

//游戏状态
enum GameStatus
{
    PLAYING,
    WIN,
    DIED
};


//棋盘尺寸

const int BOARD_GUARD_SIZE =15;  //标准的是15行15列

const int MARGIN =30;  //棋盘边缘间隙

const int CHESS_RADIUS=20;//棋子半径   before is 15

const int MARK_SIZE=6;//落子标记变长

const int BLOCK_SIZE=40;  //格子的大小

const int POS_OFFSET =BLOCK_SIZE *0.4;  //鼠标点击的模糊上限距离

const int AI_THINK_TIME =700;  //ai下期思考时间

class GameModel
{
public:
    GameModel()
    {

    }//; 加或不加都行

public:
    void startGame(GameType type);//开始游戏
    void calculateScore();//计算评分
    void actionByPerson(int row,int col);//人执行下棋
    void actionByAI(int &clickRow,int &clickCol);//机器执行下棋
    void updateGameMap(int row,int col);
    bool isWin(int row,int col);//判断游戏是否胜利
    bool isDeadGame();//判断是否和棋


    //存储当前游戏棋盘和棋子的情况，空白为0，黑棋为1，白棋为-1
    //如果是是C语言那就是数组
    std::vector<std::vector<int>> gameMapVec;
    //存储各个点位的评分情况，作为AI下棋证据
    std::vector<std::vector<int>>scoreMapVec;
    //用一个布尔状态标识下棋方
    bool playerFlag;

    GameType gameType;  //游戏模式 电脑还是玩家

    GameStatus gameStatus;  //游戏状态





};

#endif // GAMEMODEL_H
