#include<bits/stdc++.h>
using namespace std;
const int N=205;
inline int read(){
    int x=0,w=1;
    char ch=getchar();
    for(;ch<'0'||'9'<ch;ch=getchar())if(ch=='-')w=-1;
    for(;'0'<=ch&&ch<='9';ch=getchar())x=10*x+ch-'0';
    return x*w;
}
int n,k,ans;
char s[N];
void BFS(){
    queue<pair<int,int> >q;
    int X=0,ans=0;
    for(int i=0;i<n;++i)X=(X<<1)+s[i]-'0';
    q.push(make_pair(X,n));
    while(!q.empty()){
        int Y=q.front().first,d=q.front().second;q.pop();
        for(int i=1;i<=d;++i)
            for(int j=i;j<=d;++j)
                if((Y>>d-j)%(1<<j-i+1)<X)++ans;
        if(ans==k){
            for(int i=1;i<=d;++i)printf("%c",(1<<i-1)&Y?'1':'0');puts("");
            return;
        }
        if(d<10)
        q.push(make_pair(Y<<1,d+1)),q.push(make_pair(Y<<1|1,d+1)),
        q.push(make_pair(Y|1<<d,d+1)),q.push(make_pair(Y,d+1));
    }puts("Impossible");
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int id=read(),T=read();
    while(T--){
        n=read(),k=read(),scanf("%s",s),BFS();
    }return 0;
}