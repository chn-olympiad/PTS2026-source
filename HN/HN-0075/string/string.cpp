#include<bits/stdc++.h>
using namespace std;
int read(){
    int x=0,f=1;char ch=getchar();
    while(ch>'9'||ch<'0') {if(ch=='-') f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9') {x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=2005;
int n,k;
string s;
struct tree{
    int son[2],siz;
};
struct stu{
    int len;
    tree tr[N];
    void add_f(string t){
        int u=0,l=t.size();
        tr[u].siz+=l;
        for(char ch:t) {
            int c=ch-'0';
            if(!tr[u].son[c]) tr[u].son[c]=++len,tr[len].siz=0;
            u=tr[u].son[c];
            l--;
            tr[u].siz+=l;
        }
    }
    void add(string t){
        int u=0;
        tr[u].siz++;
        for(char ch:t) {
            int c=ch-'0';
            if(!tr[u].son[c]) tr[u].son[c]=++len,tr[len].siz=0;
            u=tr[u].son[c];
            tr[u].siz++;
        }
    }
    void add_back(string t){
        string ss="";
        for(int i=t.size()-1;i>=0;i--) {
            ss=t[i]+ss;
            add(ss);
        }
    }
    int query(int x){return tr[0].siz-tr[x].siz;}
};
struct node{
    string s;
    stu x;
};
void baoli(){
    // queue<node> q;
    // stu x;
    // x.len=0;memset(x.tr->son,0,sizeof(x.tr->son));
    // q.push()
}
void t1(){
    int res=n*(n+1)/2;
    if(k<res) {printf("Impossible\n");return ;}
    int last=0,now=0;string ss="";
    while(k) {
        now++;
        int d=min(now-last,n-1);
        if(k-d>=0) {
            k-=d;
            ss+="0";
        }
        else {
            ss+="1";
            last=now;
        }
    }
    cout<<ss<<'\n';
}
signed main(){
    freopen("string.in" ,"r",stdin );
    freopen("string.out","w",stdout);
    int c=read(),T=read();
    while(T--) {
        n=read(),k=read();
        cin>>s;s=" "+s;
        // if(c<=3) baoli();
        // else 
        if(4<=c&&c<=6) t1();
        // // else if(c<=9) t2();
        // // else if(c<=12) t3();
        else 
        printf("Impossible\n");
    }
    return 0;
}
/*


// int sum[N];
// struct stuu{
//     int d,cost;
//     string s;
//     bool operator<(const stuu& t)const {
//         return cost>t.cost;
//     }
// };
// int dis[N];
// void t1(){
//     int res=n*(n+1)/2;
//     if(k<res) {printf("Impossible\n");return ;}
//     int last=0,now=0,minn=0x3f3f3f3f;string ans,ss="";
//     while(k) {
//         now++;
//         int d=min(now-last,n-1);
//         if(k-d>=n) {
//             k-=d;
//             ss+="0";
//         }
//         else break;
//     }
//     priority_queue<stuu> q;
//     ss="01";
//     q.push((stuu){min(now-last,n-1),2,ss});
//     ss="1";
//     q.push((stuu){0,1,ss});
//     memset(dis,0x3f,sizeof(dis));
//     dis[1]=0;dis[2]=min(now-last,n-1);
//     while(!q.empty()) {
//         stuu h=q.top();q.pop();
//         if(dis[h.cost]>h.d) continue;
//         int i=1,nc=h.cost+1;
//         ss=h.s+"1";
//         if(h.d==k&&h.cost<minn) {
//             minn=nc;ans=h.s;
//             continue;
//         } 
//         while(1) {
//             ss+="0";
//             nc++,i++;
//             int nd=h.d+sum[i];
//             if(dis[nc]>nd&&nd<=k) {
//                 dis[nc]=nd;
//                 q.push((stuu){nd,nc,ss});
//             }
//             if(nd>k) break;
//         }
//     }
//     cout<<ss+ans<<'\n';
// }

*/