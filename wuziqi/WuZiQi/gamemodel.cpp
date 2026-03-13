#include "gamemodel.h"

#include <time.h>
#include <stdlib.h>

void GameModel::startGame(GameType type)
{
    //初始棋盘
    gameType=type;
    gameMapVec.clear();
    for(int i =0;i<BOARD_GUARD_SIZE;i++)//这边也加了1，
    {
        std::vector<int> lineBoard;
        for(int j =0; j<BOARD_GUARD_SIZE;j++)
        {
            lineBoard.push_back(0);

        }
        gameMapVec.push_back(lineBoard);
    }
        //如果是AI模式，需要初始化评分数组
        if(gameType ==AI)
        {
            scoreMapVec.clear();
            for(int i=0;i<BOARD_GUARD_SIZE;i++)
            {
                std::vector<int>lineScores;
                for(int j=0;j<BOARD_GUARD_SIZE;j++)
                {
                    lineScores.push_back(0);

                }
                 scoreMapVec.push_back(lineScores);
            }
        }
        //轮到黑方下棋为true,白方位false
        playerFlag=true;
}

void GameModel::calculateScore()
{
    //统计连子
     int personNum=0;//玩家连子
     int botNum=0;
     int emptyNum=0;//各方向空白位个数

     //清空评分数组,先从干净的容器开始
     scoreMapVec.clear();
             for(int i=0;i<BOARD_GUARD_SIZE;i++)
             {
                 std::vector<int>lineScores;//创建一个新的一维数组  每次循环都会创建一个新的空行
                 for(int j=0;j<BOARD_GUARD_SIZE;j++)
                 {
                     lineScores.push_back(0);

                 }
                 scoreMapVec.push_back(lineScores);//内层循环，往这一行里连续添加15个0
             }
             //遍历8个空白点,如果能帮玩家连成线就加分（防守），如果能帮自己连成线也加分（进攻），最后选总分最高的位置下棋
     //计分（此处是完全遍历，其实可以用bfs或者dfs 加减枝降低复杂度，通过调整权重值，调整AI智能程度以及攻守风格)
     for(int row=0;row<BOARD_GUARD_SIZE;row++)
     {
         for(int col=0;col<BOARD_GUARD_SIZE;col++)
         {
             //空白点就算
             if(row>0&&col>0&&gameMapVec[row][col]==0)
             {
                 //遍历周围八个方向
                 for(int y=-1;y<=1;y++)
                 {
                     for(int x=-1;x<1;x++)
                     {
                         //重置
                          personNum=0;//玩家连子
                          botNum=0;
                          emptyNum=0;//各方向空白位个数

                         if(!(y == 0&&x == 0))
                         {
                             //每个方向延伸4个子
                             //对玩家白子评分（正反两个方向)
                             for(int i=1;i<=4;i++)
                             {
                                 if(row+i*y>0&&row+i*y<BOARD_GUARD_SIZE&&  //每个点四个方向有多少棋子
                                         col+i*x>0&&col+i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row+i*y][col+i*x]==1)//真人玩家的子
                                 {
                                     personNum++;
                                 }
                                 else if(row+i*y>0&&row+i*y<BOARD_GUARD_SIZE&&
                                         col+i*x>0&&col+i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row+i*y][col+i*x]==0)//空白位
                                 {
                                     emptyNum++;
                                     break;
                                 }
                                 else//出边界
                                     break;
                             }
                             for(int i=1;i<=4;i++)
                             {
                                 if(row-i * y>0&&row-i*y<BOARD_GUARD_SIZE&&
                                         col-i * x>0&&col-i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row-i*y][col-i*x]==1)//玩家的子
                                 {
                                     personNum++;
                                 }
                                 else if(row-i*y>0&&row-i*y<BOARD_GUARD_SIZE&&
                                         col-i*x>0&&col-i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row-i*y][col-i*x]==0)//空白位
                                 {
                                     emptyNum++;
                                     break;
                                 }
                                 else
                                     break;//有棋子了
                             }
                             if(personNum==1)//杀二
                                 scoreMapVec[row][col]+=10;
                             else if(personNum==2)//杀三
                             {
                                 if(emptyNum==1)
                                     scoreMapVec[row][col]+=30;
                                 else if(emptyNum==2)
                                     scoreMapVec[row][col]+=40;
                             }
                             else if(personNum==3)//杀四
                             {
                                 //量变空位不一样，优先级不一样
                                 if(emptyNum==1)
                                     scoreMapVec[row][col]+=60;
                                 else if(emptyNum==2)
                                     scoreMapVec[row][col]+=110;
                             }
                             else if(personNum==4)//杀五
                                 scoreMapVec[row][col]+=10100;
                             //进行清空
                             emptyNum=0;


                             //AI棋子评分
                             for(int i=1;i<=4;i++)
                             {
                                 if(row+i*y>0&&row+i*y<BOARD_GUARD_SIZE&&
                                         col+i*x>0&&col+i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row+i*y][col+i*x]==-1)//玩家子
                                 {
                                     botNum++;
                                 }
                                 else if(row+i*y>0&&row+i*y<BOARD_GUARD_SIZE&&
                                         col+i*x>0&&col+i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row+i*y][col+i*x]==0)//空白位
                                 {
                                     emptyNum++;
                                     break;
                                 }
                                 else
                                     break;
                             }

                             for(int i=1;i<=4;i++)
                             {
                                 if(row-i*y>0&&row-i*y<BOARD_GUARD_SIZE&&
                                         col-i*x>0&&col-i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row-i*y][col-i*x]==-1)//AI的子
                                 {
                                     botNum++;
                                 }
                                 else if(row-i*y>0&&row-i*y<BOARD_GUARD_SIZE&&
                                         col-i*x>0&&col-i*x<BOARD_GUARD_SIZE&&
                                         gameMapVec[row-i*y][col-i*x]==0)//空白位
                                 {
                                     emptyNum++;
                                     break;
                                 }
                                 else
                                     break;
                             }

                             if(botNum==0)//
                                 scoreMapVec[row][col]+=5;
                             else if(botNum==1)
                                 scoreMapVec[row][col]+=10;
                             else if(botNum==2)
                             {
                                 if(emptyNum==1)
                                     scoreMapVec[row][col]+=25;
                                 else if(emptyNum==2)
                                     scoreMapVec[row][col]+=50;
                             }
                             else if(botNum==3)
                             {
                                 if(emptyNum==1)
                                     scoreMapVec[row][col]+=55;
                                 else if(emptyNum==2)
                                     scoreMapVec[row][col]+=100;
                             }
                             else if(botNum>=4)
                                 scoreMapVec[row][col]+=20000;//具有最高优先级
                         }
                     }
                 }
             }
         }
     }
 }


void GameModel::actionByPerson(int row, int col)
{
    updateGameMap(row,col);
}

void GameModel::actionByAI(int &clickRow, int &clickCol)
{
    //计算评分
    calculateScore();

    //从评分中找出最大分数的位置
    int maxScore =0;
    std::vector<std::pair<int,int>> maxPoints;

    for(int row =1; row< BOARD_GUARD_SIZE;row++)
        for(int col =1; col <BOARD_GUARD_SIZE ; col++)
        {
            //前提是这个坐标是空的
            if(gameMapVec[row][col] == 0)
            {
                if(scoreMapVec[row][col] > maxScore)  //找最大的数和坐标
                {
                    maxPoints.clear();
                    maxScore = scoreMapVec[row][col];
                    maxPoints.push_back(std::make_pair(row,col));
                }
                else if(scoreMapVec[row][col] == maxScore)  //如果有多个最大值
                    maxPoints.push_back(std::make_pair(row,col));
            }
        }
    //随机落子
    srand((unsigned)time(0));
    int index =rand() % maxPoints.size();

    std::pair<int,int> pointPair =maxPoints.at(index);
    clickRow =pointPair.first;//记录落子点
    clickCol = pointPair.second;
    updateGameMap(clickRow,clickCol);
}

void GameModel::updateGameMap(int row, int col)
{
    if(playerFlag)//是黑棋
    {
        gameMapVec[row][col]=1;//枚举更好
    }
        else

        gameMapVec[row][col]=-1;
        //换手

        playerFlag =!playerFlag;


}

bool GameModel::isWin(int row, int col)
{
    //如何定义游戏胜利
    //水平方向是否有5个子
    //检查以当前位置为中心，水平方向上有没有5个连续的相同棋子
    /*
 判断 落下的在整个这一行上如果连续，必须有5个，那么不管col在哪，在i的循环中，
左边的数字必须减去i必须大于0，就是要在棋盘上，然后假设连续，右边的第四个位置必须也在棋盘上，
接下来，在行不变的情况下，判断，这几个连续的数组存储的信息是否一样
     */
    for(int i =0; i<5;i++)
    {
        if((col - i >0) &&//这边可以加个0  ，那样就可以选择最左边第0列
            (col-i +4 <BOARD_GUARD_SIZE )&&
                    (gameMapVec[row][col -i] == gameMapVec[row][col-i+1]) &&
                   (gameMapVec[row][col -i] == gameMapVec[row][col-i+2] )&&
                   ( gameMapVec[row][col -i] == gameMapVec[row][col-i+3] )&&
                   (gameMapVec[row][col -i] == gameMapVec[row][col-i+4]))
                    return true;
    }

    for(int i=0;i<5;i++)
    {
        if((row-i>0) &&
            (row -i +4 <BOARD_GUARD_SIZE) &&
                (gameMapVec[row-i][col]== gameMapVec[row-i+1][col]) &&
            (gameMapVec[row-i][col]== gameMapVec[row-i+2][col]) &&
                (gameMapVec[row-i][col]  == gameMapVec[row-i+3][col]) &&
                (gameMapVec[row-i][col] == gameMapVec[row-i+4][col]))
                return true;
    }
    //   /方向和  \方向  行增加  列减少  从上到下
    for(int i=0;i<5;i++)
    {
        //以当前落子点为基准，往右下方向偏移的行数
        if((row+i <BOARD_GUARD_SIZE) &&  //   终点行不能超下界检查最下面那个点是否落在棋盘内
            (row+i-4 >0 ) &&//起点行不能超上界
                (col -i >0) &&//终点列不能超左界
                (col-i+4<BOARD_GUARD_SIZE) &&//起点列保证在棋盘内
                gameMapVec[row+i][col-i] == gameMapVec[row +i -1][col -i+1] &&
                gameMapVec[row+i][col-i] == gameMapVec[row +i -2][col -i+2]&&
                gameMapVec[row+i][col-i] ==gameMapVec[row +i -3][col -i+3]&&
                gameMapVec[row+i][col-i] ==gameMapVec[row+i-4][col-i+4])
            return true;
    }
    //行减少 列减少
    for(int i=0;i<5;i++)
    {
        if((row -i >0) &&  //左上角那个不能超上界
            (row -i +4 <BOARD_GUARD_SIZE) &&  //下面的不能超下界
                (col -i >0 ) &&  //左上角
                (col -i +4) <BOARD_GUARD_SIZE &&  //右下角
                gameMapVec[row -i][col -i] == gameMapVec[row -i+1][col -i +1] &&
                gameMapVec[row -i][col -i] == gameMapVec[row -i +2][col -i+2] &&
                gameMapVec[row-i][col -i] ==gameMapVec[row - i +3][col -i +3] &&
                gameMapVec[row-i][col-i] ==gameMapVec[row - i +4][col -i +4])
                return true;
        /*
              (row-i, col-i)：↖ 左上

             (row-i, col+i)：↗ 右上

(row+i, col-i)：↙ 左下

(row+i, col+i)：↘ 右下

         */
    }
    return false;
}
