#include <iostream>
#include <vector>
#include "perm.h"
using namespace std;
vector<int> ans;
void init(int c, int t) {
    ans.clear();
    return;
}
bool flag[100005];
vector<int> perm(int n) {
    ans.clear();
    for(int i=0;i<=n-1;i++)
    {
        ans.push_back(-1);
        flag[i]=false;
    }
    int lst=1;
    ans[0]=0;
    flag[0]=true;
    for(int i=1;i<=n-1;i++)
    {
        int tmp=query(0,i);
        if(tmp==lst) continue;
        ans[i]=lst;
        flag[lst]=true;
        lst=tmp;
    }
    int num=n-1;
    for(int i=n-1;i>=0;i--)
    {
        if(ans[i]>=0) continue;
        while(flag[num]==true) num--;
        ans[i]=num;
        flag[num]=true;
    }
    return ans;
}
