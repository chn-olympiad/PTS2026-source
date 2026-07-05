#include<bits/stdc++.h>
#define pii std::pair<int,int>
#define maxn 300005
int fa[maxn],p[maxn],sv[maxn],lans,rans,pos[maxn],now,rs[maxn];
inline int find(int u){return u == fa[u]?u:fa[u] = find(fa[u]);}
int query(int l,int r);
void init(int c,int t)
{

}
std::map<pii,int>mp;
std::vector<int>perm(int n)
{
    for(int i = 0;i<n;++i)
        fa[i] = i,pos[i] = -1;
    rs[0] = n;
    int l = 0,r = 0;
    for(int i = 1;i<n;++i)
    {
        rs[i] = query(i,n-1);
        if(!rs[i])break;
        else if(rs[i]!=rs[i-1])
            pos[rs[i]] = i-1;
        l = r = i;
    }
    fa[l] = l+1,now = l,p[l] = 0;
    rans = rs[l],lans = query(0,l);
    for(int i = 1;i<n-1;++i)
    {
        if(pos[i]!=-1)
        {
            l = pos[i],rans = rs[l];
            now = l,p[now] = i,fa[now] = now+1;
        }
        else if(lans>i&&rans>i)
        {
            now = find(now);
            p[now] = i,fa[now] = now+1;
            // printf("%d*****\n",now);
        }
        else if(lans>i)
        {
            --l;
            while(l>0&&(rans = query(l,n-1)) == i)--l;
            now = l,p[l] = i,fa[now] = now+1;
            if(l == 0)rans = n;
        }
        else
        {
            ++r;
            while(r<n-1&&(lans = query(0,r)) == i)++r;
            p[r] = i,fa[r] = r+1;
            if(r == n-1)lans = n;
        }
        //printf("%d %d %d %d %d\n",lans,rans,l,r,i);
        //for(int i = 0;i<n;++i)printf("%d ",fa[i]);putchar('\n');
    }
    p[find(0)] = n-1;
    std::vector<int>ret;
    for(int i = 0;i<n;++i)ret.push_back(p[i]);
    return ret;
}
// std::vector<int>ANS;
// int main()
// {
//     int N,C,T;
//     scanf("%d",&T);
//     while(T--)
//     {
//         scanf("%d",&N);
//         ANS = perm(N);
//         for(int i = 0;i<N;++i)
//             printf("%d ",ANS[i]);
//     }
//     return 0;
// }
