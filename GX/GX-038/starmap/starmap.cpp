#include "starmap.h"
#define MXN 525
#include<queue>
#include<vector>
int cs,T,ind[MXN];
bool e[MXN][MXN];
void init(int c, int t) {
    cs=c;T=t;
    return;
}
typedef std::pair<int,int>E;
std::queue<E>q;
std::vector<int>ops[MXN*MXN/2];
std::priority_queue<E,std::vector<E>,std::greater<E> >pq;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int opt=0;
    int res=m;
    if(k==3){
        //report(n*(n-1)/2-1);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)e[i][j]=0;
        }
        for(int i=0;i<m;i++){
            q.push({u[i],v[i]});
            e[u[i]][v[i]]=e[v[i]][u[i]]=1;
        }

        for(int i=1;i<=n;i++){//empty traingle check
            for(int j=1;j<=n;j++){
                if(j==i)continue;
                for(int y=1;y<=n;y++){
                    if(y==j||y==i)continue;
                    if(e[i][j]==0&&e[j][y]==0&&e[i][y]==0){
                        e[i][j]=e[j][i]=e[i][y]=e[y][i]=e[j][y]=e[y][j]=1;
                        q.push({i,j});
                        q.push({i,y});
                        q.push({j,y});
                        res+=3;
                        ops[++opt].push_back(i);
                        ops[opt].push_back(j);
                        ops[opt].push_back(y);
                    }
                }
            }
        }
        while(!q.empty()){//run it
            //ops.clear();
            E tp=q.front();
            q.pop();
            int nu=tp.first,nv=tp.second;
            bool flag=0;
            for(int i=1;i<=n;i++){
                if(i==nu||i==nv)continue;
                if(e[nu][i]==0&&e[nv][i]==0){
                    e[nu][i]=e[i][nu]=1;
                    e[nv][i]=e[i][nv]=1;
                    e[nu][nv]=e[nv][nu]=0;
                    q.push({i,nu});
                    q.push({i,nv});
                    ops[++opt].push_back(nu);
                    ops[opt].push_back(nv);
                    ops[opt].push_back(i);
                    res++;
                    flag=1;
                    break;
                }
            }

        }
        for(int ty=1;ty<=3;ty++){//run it again and again
            for(int i=1;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    if(e[i][j]==1)q.push({i,j});
                }
            }
            while(!q.empty()){
                //ops.clear();
                E tp=q.front();
                q.pop();
                int nu=tp.first,nv=tp.second;
                bool flag=0;
                for(int i=1;i<=n;i++){
                    if(i==nu||i==nv)continue;
                    if(e[nu][i]==0&&e[nv][i]==0){
                        e[nu][i]=e[i][nu]=1;
                        e[nv][i]=e[i][nv]=1;
                        e[nu][nv]=e[nv][nu]=0;
                        q.push({i,nu});
                        q.push({i,nv});
                        ops[++opt].push_back(nu);
                        ops[opt].push_back(nv);
                        ops[opt].push_back(i);
                        res++;
                        flag=1;
                        break;
                    }
                }

            }
        }
        for(int i=1;i<=n;i++){//then ... check again!
            for(int j=1;j<=n;j++){
                if(j==i)continue;
                for(int y=1;y<=n;y++){
                    if(y==j||y==i)continue;
                    if(e[i][j]==0&&e[j][y]==0&&e[i][y]==0){
                        e[i][j]=e[j][i]=e[i][y]=e[y][i]=e[j][y]=e[y][j]=1;
                        //q.push({i,j});
                        //q.push({i,y});
                        //q.push({j,y});
                        res+=3;
                        ops[++opt].push_back(i);
                        ops[opt].push_back(j);
                        ops[opt].push_back(y);
                    }
                }
            }
        }
        report(res);
        for(int i=1;i<=opt;i++){
            invert(ops[i]);
            ops[i].clear();
        }
    }
    else{
        for(int i=1;i<=n;i++){
                ind[i]=0;
            for(int j=1;j<=n;j++)e[i][j]=0;
        }
        for(int i=0;i<m;i++){
            q.push({u[i],v[i]});
            ind[u[i]]++;ind[v[i]]++;
            e[u[i]][v[i]]=e[v[i]][u[i]]=1;
        }
        while(!pq.empty())pq.pop();
        for(int i=1;i<=n;i++){
            pq.push({ind[i],i});
        }
        while(opt<p){
            opt++;
            for(int i=1;i<=k;i++){
                ops[opt].push_back(pq.top().second);
                pq.pop();
            }
            int del=0,add=0;
            for(int pi=0;pi<k;pi++){
                for(int pj=pi+1;pj<k;pj++){
                    int i=ops[opt][pi],j=ops[opt][pj];
                    if(e[i][j]==1)del++;
                    else add++;
                }
            }
            if(add>del){
                res+=add-del;
                for(int pi=0;pi<k;pi++){
                    for(int pj=pi+1;pj<k;pj++){
                        int i=ops[opt][pi],j=ops[opt][pj];
                        if(e[i][j]==1){
                            e[i][j]=e[j][i]=0;
                            ind[i]--;ind[j]--;
                        }
                        else {
                            e[i][j]=e[j][i]=1;
                            ind[i]++;ind[j]++;
                        }
                    }
                }
                for(int i=0;i<k;i++){
                    pq.push({ind[ops[opt][i]],ops[opt][i]});
                }
            }
            else{
                ops[opt].clear();
                opt--;break;
            }
        }
        report(res);
        for(int i=1;i<=opt;i++){
            invert(ops[i]);
            ops[i].clear();
        }
    }
}
