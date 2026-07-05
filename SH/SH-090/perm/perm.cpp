#include "perm.h"
#include <bits/stdc++.h>

//using namespace std;

const int maxn = (int)3e4+9 ;
int C,T,N;

void init(int c, int t)
{
    C=c; T=t;
    return ;
}

std::vector<int> p;

void solveB()
{
    int i=0;
    while( i<=N-1 && query(i,i)==0 )
        ++i;

    //当前第i位是0
    int now=0;
    for(int j=i;j>=0;--j)
        p[j]=now++;
    for(int j=i+1;j<=N-1;++j)
        p[j]=now++;

    //for(int j=0;j<=in-1;++j)
    //    std::cout<<p[j];

    return ;
}

int lst_l,lst_r;
std::queue<int> spc;

void place1(int left,int right,int z)
{
    /*
    for(int i=lst_l-1;i>=left+1;--i)
        spc.push(i);
    for(int i=lst_r+1;i<=right-1;++i)
        spc.push(i);

    lst_l=left;
    lst_r=right;*/

    while(lst_l>left)
        if(p[--lst_l]==-1) spc.push(lst_l);
    while(lst_r<right)
        if(p[++lst_r]==-1) spc.push(lst_r);

    //std::cout<<"place in "<<spc.front()<<std::endl;
    p[spc.front()]=z;
    spc.pop();


    return ;
}

void place2(int left,int right,int from,int to) //在l,r空位任意放置 这里后面可以优化 哪些空位没有人 每次有空位就加入候选人即可 均摊On
{
    while(lst_l>left)
        if(p[--lst_l]==-1) spc.push(lst_l);
    while(lst_r<right)
        if(p[++lst_r]==-1) spc.push(lst_r);

    while(from<=to)
    {
        p[spc.front()]=from++;
        spc.pop();
    }

    return ;
}

void solveSmall()
{
    //find 0
    int l=0,r=N-1,mid;
    while(l<r)
    {
        mid=(l+r)>>1;
        if(query(0,mid)==0) //0不在左边
            l=mid+1;
        else
            r=mid;
    }
    p[l]=0;
    lst_l=l;lst_r=r;

    //std::cout<<"find 0 in "<<l<<std::endl;

    //找到了0 开始公式化 当前确定区间[l,r] 若新数字出现在区间内则随便放都可以

    //int lst_q=1; //上一次l,r询问结果 这一次询问可以省掉 很明显前面扩大l,r时已经有过query

    for(int inum=1;inum<=N-1-1;++inum)
    {
        //std::cout<<"inum "<<inum<<std::endl;
        if(query(l,r)>inum) //inum在区间里 // 这里可以用last_q上一次问询 因为是重复问询 问lr 还能优化
        {
            place1(l,r,inum);
            continue;
        }
        //inum不在区间里 开始二分 由于搜索必须包含lr 所以不能全局二分 只能先判作有 再左右二分
        else if(query(0,r)==inum) //在右边
        {
            //std::cout<<"2 "<<std::endl;
            int il=r+1,ir=N-1,mid;
            while(il<ir)
            {
                mid=(il+ir)>>1;
                if(query(l,mid)==inum) //inum不在左边
                    il=mid+1;
                else
                    ir=mid;
            }
            //找到inum
            p[il]=inum;
            r=il;

            //std::cout<<"find "<<inum<<" in right "<<il<<std::endl;
        }
        else
        {
            int il=0,ir=l-1,mid;
            while(il<ir)
            {
                //std::cout<<"il "<<il<<"ir "<<ir<<std::endl;
                mid=((il+ir)>>1)+1; ///////////////////////////////////////////注意+1
                if(query(mid,r)==inum) //inum不在右边
                    ir=mid-1; //注意这里一定是右侧区间问询 lr区间在我要的右侧
                else
                    il=mid;
            }
            //还发现问题：二分最后一次可能仍旧找不到inum 则inum在搜索区间外 如果inum在外面确定的一格 就不会再了 我们无从得知含inum的query是什么 所以上面最好在询问一次
            //找到inum

            p[il]=inum;
            l=il;

            //std::cout<<"find "<<inum<<" in left "<<il<<std::endl;
        }
    }
    //放最后一个

    if(l==0&&r==N-1) //区间内随便放
        place1(l,r,N-1);
    else if(l!=0)
        p[0]=N-1;
    else
        p[N-1]=N-1;

    return ;
}

void solveA()
{
    //find 0
    //std::cout<<std::endl;
    int l=0,r=0,mid=0;
    p[0]=0;
    lst_l=l;lst_r=r;

    //std::cout<<"find 0 in "<<l<<std::endl;

    //找到了0 开始公式化 当前确定区间[l,r] 若新数字出现在区间内则随便放都可以

    //int lst_q=1; //上一次l,r询问结果 这一次询问可以省掉 很明显前面扩大l,r时已经有过query

    int inum=1;
    int lstq=1;
    int upnum=1;
    while(0<l||r<N-1)
    {
        //find inum
        upnum=query(0,r); //这边最多搜到几

        if(upnum>inum) //在左边 则一定找到 l不会小于-1
            while(upnum>inum)
        {
            --l;
            while( (lstq=query(l,r)) ==inum) --l;

            //std::cout<<"find "<<inum<<" in left "<<l<<std::endl;
            p[l]=inum;
            place2(l,r,inum+1,lstq-1); //把大的放到区间里即可 直接放即可 但只能放到lstq-1
            inum=lstq;
        }

        else
        {
            upnum=query(l,N-1);
            while(upnum>inum)
        {
            ++r;
            while( (lstq=query(l,r)) ==inum) ++r;

            //std::cout<<"find "<<inum<<" in right "<<r<<std::endl;
            p[r]=inum;
            place2(l,r,inum+1,lstq-1); //把大的放到区间里即可
            inum=lstq;
        }

        }
    }

    return ;
}

void solve()
{
    //find 0
    //std::cout<<std::endl;
    int l=0,r=N-1,mid;
    while(l<r)
    {
        mid=(l+r)>>1;
        if(query(0,mid)==0) //0不在左边
            l=mid+1;
        else
            r=mid;
    }
    p[l]=0;
    lst_l=l;lst_r=r;

    //std::cout<<"find 0 in "<<l<<std::endl;

    //找到了0 开始公式化 当前确定区间[l,r] 若新数字出现在区间内则随便放都可以

    //int lst_q=1; //上一次l,r询问结果 这一次询问可以省掉 很明显前面扩大l,r时已经有过query

    int inum=1;
    int lstq=1;
    int upnum=1;
    while(0<l||r<N-1)
    {
        //find inum
        upnum=query(0,r); //这边最多搜到几

        if(upnum>inum) //在左边 则一定找到 l不会小于-1
            while(upnum>inum)
        {
            --l;
            while( (lstq=query(l,r)) ==inum) --l;

            //std::cout<<"find "<<inum<<" in left "<<l<<std::endl;
            p[l]=inum;
            place2(l,r,inum+1,lstq-1); //把大的放到区间里即可 直接放即可 但只能放到lstq-1
            inum=lstq;
        }

        else
        {
            upnum=query(l,N-1);
            while(upnum>inum)
        {
            ++r;
            while( (lstq=query(l,r)) ==inum) ++r;

            //std::cout<<"find "<<inum<<" in right "<<r<<std::endl;
            p[r]=inum;
            place2(l,r,inum+1,lstq-1); //把大的放到区间里即可
            inum=lstq;
        }

        }
    }

    //放最后的

    return ;
}

std::vector<int> perm(int n)
{
    /////////////////////////  init
    N=n;
    //p.clear();
    p.resize(N);
    while(!spc.empty()) spc.pop();

    for(int i=0;i<=N-1;++i)
        p[i]=-1; //表示空位
    /////////////////////////////////////////


    if(C>=1&&C<=8)
        solve();
    else if(C==9||C==10)
        solveA();
    else if(C==11||C==12)
        solveB();
    else
        solve();

    return p;
}

/*
交互题 没玩过 很有意思 考察平时能力和智商了 感觉偏数学问题 人工智能

1.时间
    0.5 观察 思路形成
    1.0 发现问题 编译出来的东西打不开 一直都没解决 不知道可能问题是什么 无法运行可执行文件
        现在会用了 发现原来是要在cb的perm中运行可执行文件 不能在外面运行 交互体太坑了都不教我 现场好多人卡住
    1.2 可以开始调试 solveB过了 开始思考从小到大
    2.0 块写完了 遇到调试问题 再写个程序调试
    3.0 写的差不多 但遇到问题 程序莫名其妙中间停了
        查 发现是二分的问题 确实是会四循环 但是觉得写法没问题不知道为什么这样 应该是二分；那里无效测算 想必是的
        一开始觉得没有道理为什么不输出 后面逐行调试才发现四循环了 调试是必要的 要有能力

        终于调出来了 考虑进行别的题目部分分 再优化对拍 这道题目适合生成大数据

    3.5 写对派程序太慢了 花了太多时间 现在问题在于发现n=1000要询问10000次 实在太久 需要进行优化
        hack 正常全排列 时间最长（因为我使用2分）进行优化 最好记忆化

    4.0 感觉复杂度已经on了 但是他本地跑的好慢 怀疑是checker grader的速度慢 我自己速度应该很快 个人觉得程序已经没问题了
        调正确性就好

    4.2 不要改写好的程序 现在改了之后我的暴力错掉了 在调试
        = == 写错

    4.5 终于好了 调试不容易 多打印多看 思考凡例 思考哪里有问题
        时间复杂度我个人感觉没问题 他给的grader耗时太多 所以现场我也没法做到什么优化 那没办法了

2.思路
    2.1 思考A B C 提示什么 A提示先看边缘 B方便做 C提示思考数据构造
        观察官方给的佯例；template_perm 思考他这么询问是否有道理

    2.2 思考1～3 发现n=10 次数100次 可以满足n^2 也就是可以全询问
        思考B 发现只需找到0所在即可 甚至可以线性扫描拿到满分

        以上提示 有了初步思路 从最小确定到最大即可 接下来先写BF

    2.3 根据以上 获得启发 首先边缘可以确定 其次应该是从小往大确定 发现C意义 官方hack让你不方便从小往大
        发现一点难点 这样的题难调试 不过反应过来了可以直接输出内容 最后记得删除
        还是难调试 不方便检查一小卡u块内容了 本来向在写个程序 发现还是很难 决定等会构造函数再打印

    2.4 进行进一步思考发现了定位法则 首先好像不用先确定边缘 我发现我的算法流程总会到边缘去 最后可以优化
        其次 现在思路 从小到大 当出现0xx1时 2放哪里都可以 因为必须带上0和1才能搜出2 所以2此时随便
            当2不在xx中 那就外面分左右 然后二分即可 往外搜对我有好处 就是接下来随便放的就多了
            这里也有优化的点 分左右二分可以把左右拼起来进行全局的二分 更快一点

        看复杂度 应该可以做到On 后面在优化吧 这个exe坑了我好久 还好好了

    2.5 想到了 一次次二分 一个一个数搜上去太慢 可以使用均摊On 线性询问 从0开始向两边扩大 单边向外搜索

    -std=gnu++14 -O2 -static -fsanitize=address,undefined -g
    -lasan -lubsan

    g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
    g++ grader.cpp template_perm.cpp -o perm -std=gnu++14 -O2 -static

    废掉的 全局二分

        //两个阶段 二分区间从包含lr到不包含
        while(il<l&&r<ir && il<=ir)
        {
            mid=(l-il+ir-r)>>1; //将空区间拼起来 二分更快

            mid= (il+mid)<l ? mid : mid+(r-l+1) ; //定位到mid点
            if(query(il,mid)==inum) //inum不在左边
                l=mid+1;
            else
                r=mid;
        }
        il= il==l? r+1 : il;
        ir= ir==r? l-1 : ir;
        while(il<=ir) //当ir==il时一定在同一侧
        {
            mid=(il+ir)>>1; //将空区间拼起来 二分更快
            if(query(il,mid)==inum) //inum不在左边
                l=mid+1;
            else
                r=mid;
        }
*/
