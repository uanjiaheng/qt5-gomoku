#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "gamemodel.h"
#include <QPainter>
#include <QMouseEvent>
#include <math.h>
#include <QDebug>
#include <QMessageBox>
#include <QTimer>
# pragma execution_character_set("utf-8")
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //setMouseTracking(true);

    //设置窗口大小
    setFixedSize(MARGIN*2 +BLOCK_SIZE*BOARD_GUARD_SIZE,
                 MARGIN*2+BLOCK_SIZE*BOARD_GUARD_SIZE);
    //窗口大小 边界左右各一个空白，多少行，每行多少像素
    //初始化要放在构造函数里面
    initGame();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    //绘制棋盘
    painter.setRenderHint(QPainter::Antialiasing,true);//抗锯齿
    for(int  i=0;i<=BOARD_GUARD_SIZE;i++)//因为从0开始，不用加1  多绘制一行 但是因为窗口限制，多余的看不见
    {
        //从左到右，第i+1条竖线
        painter.drawLine(MARGIN +BLOCK_SIZE*i,MARGIN,MARGIN+BLOCK_SIZE*i,size().height()-MARGIN);
        //从上到下，第i+1条横线
        painter.drawLine(MARGIN,MARGIN+BLOCK_SIZE*i,size().width()-MARGIN,MARGIN+BLOCK_SIZE*i);
    }
    //绘制选中点
    QBrush brush ;
    brush.setStyle(Qt::SolidPattern);
    //绘制落子标记
    if(clickPosRow > 0 && clickPosRow < BOARD_GUARD_SIZE &&
            clickPosCol > 0 && clickPosCol < BOARD_GUARD_SIZE &&  //这边和上边加了= 还有就是加了1
            game->gameMapVec[clickPosRow][clickPosCol]==0)
    {
        if(game->playerFlag)
            brush.setColor(Qt::black);
        else
            brush.setColor(Qt::white);
        painter.setBrush(brush);
        painter.drawRect(MARGIN +BLOCK_SIZE * clickPosCol -MARK_SIZE/2,MARGIN+BLOCK_SIZE*clickPosRow-MARK_SIZE/2,MARK_SIZE,MARK_SIZE);
    }

    //绘制棋子tabletview  表格
    for(int i=0;i<BOARD_GUARD_SIZE;i++)
    {
        for(int j=0;j<BOARD_GUARD_SIZE;j++)
        {
            if(game->gameMapVec[i][j] ==1)
            {
                brush.setColor(Qt::black);
                painter.setBrush(brush);
                painter.drawEllipse(MARGIN+BLOCK_SIZE*j-CHESS_RADIUS/2,MARGIN+BLOCK_SIZE*i-CHESS_RADIUS/2,CHESS_RADIUS,CHESS_RADIUS);

                //坐标和高度、宽度
            }
            else if(game->gameMapVec[i][j] == -1)
            {
                brush.setColor(Qt::white);

                painter.setBrush(brush);
                painter.drawEllipse(MARGIN+BLOCK_SIZE*j-CHESS_RADIUS/2,MARGIN+BLOCK_SIZE*i-CHESS_RADIUS/2,CHESS_RADIUS,CHESS_RADIUS);
            }

        }

    }
    //判断输赢
    //先从游戏的底层数据进行判断  开发常识
    if(clickPosRow > 0 && clickPosRow < BOARD_GUARD_SIZE && //判断上次选择的行号与列号是否合法
            clickPosCol >0 && clickPosCol <BOARD_GUARD_SIZE &&
           ( game->gameMapVec[clickPosRow][clickPosCol] == 1 ||
        game->gameMapVec[clickPosRow][clickPosCol]== -1 ))
    {
        if(game->isWin(clickPosRow,clickPosCol)
                && game->gameStatus ==PLAYING)
        {

            game->gameStatus =WIN;
    //QSound::play()
    QString str;
    if(game->gameMapVec[clickPosRow][clickPosCol]==1)
        str="黑棋";
    else if (game->gameMapVec[clickPosRow][clickPosCol]==-1)
        str ="白棋";
    QMessageBox::StandardButton  btnValue  =QMessageBox::information(this,"五子棋决战",str+"胜利!");

    if(btnValue ==QMessageBox::Ok)
    {
        game->startGame(game_type);
        game->gameStatus=PLAYING;
    }
        }
}
}

void MainWindow::initGame()
{
    //初始化游戏模型
    game =new GameModel;
    initAIGame();
}

void MainWindow::initAIGame()
{
    game_type=AI;
    game->gameStatus =PLAYING;//指针需要通过->访问 引用是.

    //在数据模型中添加初始化功能
    game->startGame(game_type);
    update();//触发 paintEvent() 的调用  异步调用
}
void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    //通过鼠标确定标记跟踪
        int x=event->x();//获取按下时的鼠标坐标
       // qDebug()<<x<<endl;
        int y=event->y();
        //边缘不能落子 不能太靠左  距离大于（左边缘+半个格子）
        //不能太靠右  整体的尺寸减去边缘-半个格子
        //不能太靠上  一样的
        if(x>=MARGIN- BLOCK_SIZE/2&&
                x<size().width()-MARGIN + BLOCK_SIZE/2&&
                y>=MARGIN - BLOCK_SIZE/2&&
                y<size().height()-MARGIN + BLOCK_SIZE/2)   //原来加BLOCK_SIZE/2变为减，减变为加
        {
            //获取最近左上角的点
            int col=(x-MARGIN)/BLOCK_SIZE;
            int row=(y-MARGIN)/BLOCK_SIZE;

            int leftTopPosX=MARGIN+BLOCK_SIZE*col;
            int leftTopPosY=MARGIN+BLOCK_SIZE*row;

            clickPosRow= -1;
            clickPosCol= -1;
            int len=0;

            selectPos=false;

            //确定误差在范围内的点，只可能确定一个出来
            len=sqrt((x-leftTopPosX)*(x-leftTopPosX)+(y-leftTopPosY)*(y-leftTopPosY));//左上角 两点间距离公式
            if(len<POS_OFFSET)//POS_OFFSET允许误差范围
            {
                clickPosRow=row;
                clickPosCol=col;//记录选中的交叉点
                if(game->gameMapVec[clickPosRow][clickPosCol]==0)//检查该位置是否为空
                {
                    selectPos=true;//标记为选中
                }
            }//右上角坐标(leftTopPosX+BLOCK_SIZE, leftTopPosY)
           len=sqrt((x-leftTopPosX-BLOCK_SIZE)*(x-leftTopPosX-BLOCK_SIZE)+(y-leftTopPosY)*(y-leftTopPosY));//右上角
           if(len<POS_OFFSET)
           {
               clickPosRow=row;
               clickPosCol=col+1;
               if(game->gameMapVec[clickPosRow][clickPosCol]==0)
               {
                   selectPos=true;
               }
           }
           len=sqrt((x-leftTopPosX)*(x-leftTopPosX)+(y-leftTopPosY-BLOCK_SIZE)*(y-leftTopPosY-BLOCK_SIZE));//左下角
           if(len<POS_OFFSET)
           {
               clickPosRow=row+1;
               clickPosCol=col;
               if(game->gameMapVec[clickPosRow][clickPosCol]==0)
               {
                   selectPos=true;
               }
           }
           len=sqrt((x-leftTopPosX-BLOCK_SIZE)*(x-leftTopPosX-BLOCK_SIZE)+(y-leftTopPosY-BLOCK_SIZE)*(y-leftTopPosY-BLOCK_SIZE));
           if(len<POS_OFFSET)//右下角
           {
               clickPosRow=row+1;
               clickPosCol=col+1;
               if(game->gameMapVec[clickPosRow][clickPosCol]==0)
               {
                   selectPos=true;
               }
           }
        }

        //保存之后也要重绘
        update();


}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if(selectPos == false)
    {
        return;
    }else
    {//在落子之前在设置为false
        selectPos =false;
    }
    chessOneByPerson();//有人下棋

    if(game_type==AI)//人机模式
    {
        //AI下棋
          //chessOneByAI();
          QTimer::singleShot(AI_THINK_TIME, this, &MainWindow::chessOneByAI);

    }
}

void MainWindow::chessOneByPerson()
{
    //根据当前存储的坐标下子
    //只有有效点击才下子，并且该处没有子
    if(clickPosRow !=-1 && clickPosCol!=-1 && game->gameMapVec[clickPosRow][clickPosCol]==0)
    {
        game->actionByPerson(clickPosRow,clickPosCol);
        //重绘
        update();
    }
}

void MainWindow::chessOneByAI()
{
    game->actionByAI(clickPosRow,clickPosCol);
    update();
}



