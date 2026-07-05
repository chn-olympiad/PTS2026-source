#include "starmap.h"
using namespace std;
const int N=500+5;
int cc;
void init(int c,int t){
    cc=c;
    return;
}
vector<int>G[N];
int in[N],in2[N];
int b[N];
int vis[N][N];
struct node{
    int a,b,c;
    node(int aa=0,int ab=0,int ac=0){
        a=aa;
        b=ab;
        c=ac;
    }
};
vector<node>ans;
int in3[N];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=0;i<m;i++){
        G[u[i]].push_back(v[i]);
        G[v[i]].push_back(u[i]);
        in3[u[i]]++;
        in3[v[i]]++;
        vis[u[i]][v[i]]=1;
        vis[v[i]][u[i]]=1;
        if((u[i]==1 && v[i]==2) || (u[i]==2 && v[i]==1)){
           in[u[i]]++;in2[u[i]]++;
           in[v[i]]++;
           in2[v[i]]++;
        }
        if((u[i]==1 && v[i]==2) || (u[i]==2 && v[i]==1)){
           in[v[i]]++,in2[v[i]]++;
           in[u[i]]++;
           in2[v[i]]++;
        }
    }
    int anss=0;
    for(int i=1;i<=n;i++){
        if(in3[i]%2==(n-1)%2){
            anss+=(n-1);
        }
        else{
            anss+=n-2;
        }
    }
    report(anss/2);
    for(int i=3;i<=n;i++){
        //cout<<"now"<<" "<<i<<endl;
        /*if(i<=6){
            for(int j=1;j<=n;j++){
                for(int z=j+1;z<=n;z++){
                    if(vis[j][z]){
                        cout<<"edge"<<" "<<j<<" "<<z<<endl;
                    }
                }
            }
        }*/
        int tot=0;
        for(int x:G[i]){
            if(x>i) continue;
            in2[x]++;
            in[x]++;
            in[i]++;
            in2[i]++;
        }
        if(in2[i]+2<=i-1){
            in2[i]=((i-1-in[i])/2)*2+in2[i];
        }
        for(int j=1;j<=i-1;j++){
            if(in2[j]+2<=i-1){
                in2[j]+=2;
            }
        }
        for(int j=1;j<=i-1;j++){
            if(in2[j]>in[j]){
                b[++tot]=j;
            }
        }
        for(int j=1;j<=tot;j++){
            if(in2[b[j]]>in[b[j]]){
                int flagg=0;
                for(int z=j+1;z<=tot;z++){
                    if(in2[b[z]]>in[b[z]] && vis[b[j]][b[z]]==0){
                        in[b[z]]+=2;
                        in[b[j]]+=2;
                        in[i]+=2;
                        //cout<<in[i]<<endl;
                        ans.push_back(node(i,b[j],b[z]));
                        vis[i][b[j]]=vis[i][b[z]]=vis[b[j]][b[z]]=1;
                        vis[b[j]][i]=vis[b[z]][i]=vis[b[z]][b[j]]=1;
                        flagg=1;
                        break;
                    }
                }
                if(flagg==0){
                    for(int z=1;z<i;z++){
                        if(z==b[j]) continue;
                        if(vis[b[j]][z])    continue;
                        in[b[j]]+=2;
                        if(vis[i][z]){
                            vis[i][z]=vis[z][i]=0;
                            in[i]--;
                        }
                        else{
                            vis[i][z]=vis[z][i]=1;
                            in[i]++;
                        }
                        if(vis[i][b[j]]){
                            vis[i][b[j]]=vis[b[j]][i]=0;
                            in[i]--;
                        }
                        else{
                            vis[i][b[j]]=vis[b[j]][i]=1;
                            in[i]++;
                        }
                        vis[b[j]][z]=vis[z][b[j]]=1;
                        ans.push_back(node(i,b[j],z));
                        break;
                    }
                }
            }
        }
        //cout<<"#"<<i<<endl;
        if(in[i]+2<=in2[i]){
            //cout<<"#"<<" "<<in[i]<<" "<<in2[i]<<endl;
            int flag1=0,flag2=0;
            for(int j=1;j<i;j++){
                if(vis[i][j])   continue;
                if(!flag1)  flag1=j;
                else{
                    ans.push_back(node(flag1,j,i));
                    vis[flag1][j]=vis[j][flag1]=0;
                    vis[i][j]=vis[j][i]=1;
                    vis[flag1][i]=vis[i][flag1]=1;
                    in[i]+=2;
                    flag1=0;
                }
            }
        }
    }
    for(auto x:ans){
        vector<int>G;
        G.push_back(x.a);
        G.push_back(x.b);
        G.push_back(x.c);
        invert(G);
    }
    for(int i=1;i<=n;i++){
        in[i]=in2[i]=in3[i]=0;
        G[i].clear();
        for(int j=1;j<=n;j++){
            vis[i][j]=0;
        }
    }
    ans.clear();
}
