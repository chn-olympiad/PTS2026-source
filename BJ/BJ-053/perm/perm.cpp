#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t)
{

}
map<pair<int,int>,int> mp;
int N;
int mq(int l,int r)
{
    //assert(0<=l && l<=r && r<=N-1);
    if(mp.find({l,r})!=mp.end()) return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
vector<int> perm(int n)
{
    N=n;
    mp.clear();
    int el=0,er=n-1,wz;
    while(el<=er)
    {
        int mid=el+er>>1;
        if(mq(0,mid)!=0) wz=mid,er=mid-1;
        else el=mid+1;
    }
    vector<int> a(n,-1); a[wz]=0;
    int l=wz,r=wz,now=1,lst=0;
    while(now<n)
    {
        if(lst>now || mq(0,r)>now)
        {
            if(lst<=now) lst=mq(0,r);
            while(mq(l-1,r)==now) --l;
            --l,a[l]=now;
            int gt=mq(l,r),wz=l;
            for(int i=now+1; i<=gt-1; ++i)
            {
                while(a[wz]!=-1) ++wz;
                a[wz]=i;
            }
            //assert(wz<=r);
            now=gt;
        }
        else
        {
            while(mq(l,r+1)==now) ++r;
            ++r,a[r]=now;
            int gt=mq(l,r),wz=r;
            for(int i=now+1; i<=gt-1; ++i)
            {
                while(a[wz]!=-1) --wz;
                a[wz]=i;
            }
            //assert(wz>=l);
            now=gt;
        }
    }
    return a;
}
/*
一个退役选手的一点感受。写于 13:32，比赛延后 15min，或许是为了让像我一样的许多退役选手再流连一会，细细品味这段难忘的旅程吗？
NOIp 2025 的失利已经注定了省选后的退役，所以这场比赛打得很放松。
于是我终于意识到比赛的结果本身并不产生意义，就像人注定会死亡一样，所谓的永恒的结果只是幻想。
但是这并不能否定追求它的意义，比赛是对让人在过程中创造存在的意义的激励和目标，它让我们有目的地度过这些时光。这些经历和体现个人独特价值的选择，才是人生根本的意义。
就像这场比赛，即使已经没有希望，但写出的每一份代码，过的每个样例都让我很快乐。这并不是幻想还有希望所致，而是因为我真正地存在于这些时光，那些努力都是真实可感的。
如果我即将死亡，我希望我会想，我活在人生的每一个瞬间里。
*/
