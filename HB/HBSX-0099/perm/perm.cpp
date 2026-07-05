#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N=15;
void init(int c, int t) {
    return;
}
int ask(vector<int> tmp,int n)
{
    bool book[N];
    memset(book,false,sizeof book);
    for(int num:tmp)
        book[num]=true;
    for(int i=0;i<=n;i++)
        if(!book[i])
            return i;
}
bool check(vector<int> tmp)
{
    int n=tmp.size();
    for(int l=0;l<n;l++)
    {
        for(int r=l;r<n;r++)
        {
            int mex=ask(vector<int>(tmp.begin()+l,tmp.begin()+r),n);
            if(mex!=query(l,r))
                return false;
        }
    }
    return true;
}
vector<int> perm(int n) {
    vector <int> ans;
    for(int i=0;i<n;i++)
        ans.push_back(i);
    do
    {
        if(check(ans))
            return ans;
    }while(next_permutation(ans.begin(),ans.end()));
}
