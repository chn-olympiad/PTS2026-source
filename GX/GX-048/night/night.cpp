#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#define ll long long
using namespace std;
const int N=300;
int c,T,n,m,p[N];
vector<int>a,b;
bool work(int id,vector<int>x)
{
//    for(int y:x) printf("%d ",y);puts("");

    if(x.size()==m+1)
    {
        for(int i=1;i<=m;i++) if(x[i]!=b[i]) return 0;
        return 1;
    }
    vector<int>tmp=x;
    int res=tmp[1]^tmp[2];

//    for(int x:tmp) printf("%d ",x);puts("");

    tmp.erase(tmp.begin()+1,tmp.begin()+3);
    tmp.push_back(res);

//    for(int x:tmp) printf("%d ",x);puts("");

    p[id]=1;
    if(work(id+1,tmp)) return 1;

    tmp=x;

//    for(int x:tmp) printf("%d ",x);puts("");

    res=tmp.back();tmp.pop_back();
    res^=tmp.back();tmp.pop_back();
    tmp.insert(tmp.begin()+1,res);

//    for(int x:tmp) printf("%d ",x);puts("");

    p[id]=2;
    if(work(id+1,tmp)) return 1;
    return 0;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--)
    {
        scanf("%d%d",&n,&m);
        a.clear(),b.clear();
        a.push_back(0),b.push_back(0);
        int s1=0,s2=0;
        for(int i=1,x;i<=n;i++) scanf("%d",&x),s1^=x,a.push_back(x);
        for(int i=1,x;i<=m;i++) scanf("%d",&x),s2^=x,b.push_back(x);
        if(s1!=s2)
        {
            puts("No");
            continue;
        }
        if(n==m)
        {
            int f=1;
            for(int i=1;f&&i<=n;i++)
                if(a[i]!=b[i]) f=0;
            if(f) printf("Yes\n\n");
            else puts("No");
            continue;
        }
        if(m==1)
        {
            puts("Yes");
            for(int i=1;i<n;i++) printf("1 ");
            puts("\n");
            continue;
        }
        if(c<=2)
        {
            if(work(1,a))
            {
                puts("Yes");
                for(int i=1;i<=n-m;i++) printf("%d ",p[i]);
                puts("");
            }
            else puts("No");
            continue;
        }
        puts("Yes");
        for(int i=1;i<=n-m;i++) printf("1 ");
        puts("");
    }
	return 0;
}
