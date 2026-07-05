#include <bits/stdc++.h>
using namespace std;
int T;
int n,m;
deque <int> a,b;

vector <int> ans;//记录操作序列
bool dfs(int x)//x表示操作次数
{
    if(x==n-m)
    {
        if(a==b)
            return true;
        return false;
    }

    int tmp;
    //先进行第一个操作
    int front1,front2;//开头的两个数字
    front1=a.front();a.pop_front();
    front2=a.front();a.pop_front();
    ans.push_back(1);//记录操作
    tmp=front1^front2;
    a.push_back(tmp);//异或后加入b序列
    if(dfs(x+1))
        return true;//操作可行

    //恢复b序列并删除刚才的操作
    a.push_front(front2);a.push_front(front1);
    a.pop_back();
    ans.pop_back();

    //再进行第二个操作
    int back1,back2;
    back1=a.back();a.pop_back();
    back2=a.back();a.pop_back();
    ans.push_back(2);
    tmp=back1^back2;
    a.push_front(tmp);
    if(dfs(x+1))
        return true;//操作可行

    //恢复b序列并删除刚才的操作
    a.push_back(back2);a.push_back(back1);
    a.pop_front();
    ans.pop_back();
    
    return false;//两个操作都不可行
}
void solve1()
{
    ans.clear();
    if(!dfs(0))//无解
        cout<<"No"<<endl;
    else
    {
        cout<<"Yes"<<endl;
        for(int op:ans)
            cout<<op<<" ";
        cout<<endl;
    }
    return ;
}

void solve2()
{
    ans.clear();
    while(a.size()>1)
    {
        ans.push_back(2);
        int back1=a.back();a.pop_back();
        int back2=a.back();a.pop_back();
        int tmp=back1^back2;
        a.push_front(tmp);
    }
    if(a==b)
    {
        cout<<"Yes"<<endl;
        for(int op:ans)
            cout<<op<<" ";
        cout<<endl;
    }
    else
        cout<<"No"<<endl;
}
void clear()
{
    while(!a.empty())
        a.pop_back();
    while(!b.empty())
        b.pop_back();
}
void solve()
{
    clear();
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        int x;cin>>x;
        a.push_back(x);
    }
    for(int i=1;i<=m;i++)
    {
        int x;cin>>x;
        b.push_back(x);
    }
    if(n<=16)//对于n<=16的情况，直接爆搜
        solve1();
    else if(m==1)//对于m=1的情况，直接全部异或
        solve2();
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    {int c;cin>>c;}//过滤掉无用的c
    cin>>T;
    while(T--)
        solve();
    return 0;
}
/*
cd /home/user/Desktop/HBSX-0099/night
g++ checker.cpp -o checker -std=gnu++14 -O2 -static
./checker night.in night.out
用Shift+Ctrl+V复制
*/