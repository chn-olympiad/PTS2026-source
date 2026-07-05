#include<bits/stdc++.h>
#define pa pair<int,int>
#define pa2 pair<int,pa>
#define N 205
#define K 3050
using namespace std;
struct node{
    int qianzhui;
    int yongyuan;
    int yiyou;
    int lai;
    bool daodaguo;
    bool op;
};
bitset<K>mp[2][N][K];
char s[N];
int pre[N];
int tiao[N][2];
int xink[N][2];
int guoguan[N][2];
vector<int>dp[2];
vector<node>zhi;
int n,k;
int bijiao(int l1,int r1,int l2,int r2){
    int len=r1-l1+1;
    for(int i=1;i<=len;i++){
        if(s[l1+i-1]!=s[l2+i-1])return 0;
    }
    return 1;
}
void bian(node &x,int op,int lai){
    // puts("---------------");
    // printf("111 %d %d %d %d\n",x.qianzhui,x.yongyuan,x.yiyou,x.daodaguo);
    // printf("tiao %d\n",op);
    x.yiyou+=x.yongyuan;
    x.yiyou+=xink[x.qianzhui][op];
    x.yongyuan+=guoguan[x.qianzhui][op];
    x.qianzhui=tiao[x.qianzhui][op];
    if(x.qianzhui==n)x.daodaguo=1;
    x.lai=lai;x.op=op;
    // printf("222 %d %d %d %d\n",x.qianzhui,x.yongyuan,x.yiyou,x.daodaguo);
    // puts("---------------");
    return;
}
int cnt=0;
void jiaru(int now,node &x){
    if(x.yiyou>k)return;
    if(x.yiyou==k&&x.daodaguo){
        cnt++;zhi.push_back(x);
        dp[now].push_back(cnt);
    }
    else {
        if(x.yongyuan>k)return;
        if(mp[x.daodaguo][x.qianzhui][x.yongyuan][x.yiyou])return;
        mp[x.daodaguo][x.qianzhui][x.yongyuan][x.yiyou]=1;
        cnt++;zhi.push_back(x);
        dp[now].push_back(cnt);
    }
    return;
}
void solve(){
    scanf("%d%d",&n,&k);
    scanf("%s",s+1);
    pre[0]=pre[1]=0;
    for(int i=2;i<=n;i++){
        pre[i]=pre[i-1];
        while(pre[i]!=0&&s[pre[i]+1]!=s[i])pre[i]=pre[pre[i]];
        if(s[pre[i]+1]==s[i])pre[i]++;
    }
    s[n+1]='#';
    tiao[0][0]=tiao[0][1]=0;
    for(int i=0;i<=n;i++){
        tiao[i][0]=tiao[pre[i]][0];
        tiao[i][1]=tiao[pre[i]][1];
        if(s[i+1]=='0')tiao[i][0]=i+1;
        if(s[i+1]=='1')tiao[i][1]=i+1;
    }
    for(int i=0;i<=n;i++){
        vector<int>yiyang;
        for(int j=1;j<=i+1;j++){
            if(bijiao(1,i-j+1,j,i)){
                yiyang.push_back(i-j+1);
            }
        }
        xink[i][0]=xink[i][1]=0;
        guoguan[i][0]=guoguan[i][1]=0;
        for(int len:yiyang){
            if(len==n)continue;
            // printf("%d %d\n",i,len);
            if(len<=n-2){
                if('0'<=s[len+1])xink[i][0]++;
                if('1'<=s[len+1])xink[i][1]++;
            }
            else {
                if('0'<s[len+1])xink[i][0]++;
                if('1'<s[len+1])xink[i][1]++;
            }
            if('0'<s[len+1])guoguan[i][0]++;
            if('1'<s[len+1])guoguan[i][1]++;
        }
        // printf("%d %d %d %d %d\n",i,xink[i][0],xink[i][1],guoguan[i][0],guoguan[i][1]);
    }
    // return ;
    for(int op=0;op<=1;op++){
        for(int i=0;i<=n;i++){
            for(int j=0;j<=k;j++){
                mp[op][i][j].reset();
            }
        }
    }
    node root;root.qianzhui=0;root.yongyuan=0;
    root.yiyou=0,root.lai=-1,root.op=0;root.daodaguo=0;
    zhi.clear();cnt=-1;
    int now=0;dp[now].clear();
    jiaru(now,root);
    for(int ANS=0;;ANS++){
        // if(ANS%100==0)cerr<<ANS<<"\n";
        dp[now^1].clear();
        if(dp[now].empty()){
            puts("Impossible");
            return;
        }
        for(int id:dp[now]){
            int qianzhui=zhi[id].qianzhui;
            int yongyuan=zhi[id].yongyuan;
            int yiyou=zhi[id].yiyou;
            int daodaguo=zhi[id].daodaguo;
            // printf("%d %d %d %d\n",qianzhui,yongyuan,yiyou,daodaguo);
            if(yiyou==k&&daodaguo){
                string ans;
                while(id!=-1){
                    if(zhi[id].op==0)ans.push_back('0');
                    if(zhi[id].op==1)ans.push_back('1');
                    id=zhi[id].lai;
                }
                for(int i=0;i<ANS/2;i++){
                    swap(ans[i],ans[ANS-i-1]);
                }
                // printf("%d\n",ANS);
                for(int i=0;i<ANS;i++){
                    putchar(ans[i]);
                }
                puts("");
                return;
            }
            node xianzai1=zhi[id];
            node xianzai2=zhi[id];
            bian(xianzai1,0,id);
            bian(xianzai2,1,id);
            jiaru(now^1,xianzai1);
            jiaru(now^1,xianzai2);
        }
        now^=1;
    }
    return;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int Ceshidian,t;scanf("%d%d",&Ceshidian,&t);
    while(t--){
        solve();
        // cerr<<"ok"<<"\n";
    }
    return 0;
}