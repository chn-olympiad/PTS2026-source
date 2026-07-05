#include "perm.h"
void init(int c,int t){
    return ;
}
std::vector<int> perm(int n){
    std::vector<int> p;
    for(int i=0;i<n;++i){
        p.push_back(-1);
    }
    std::vector<int> q;
    for(int i=0;i<n;++i){
        q.push_back(1);
    }
    int x=-1;
    for(int i=1;i<n;++i){
        int y=query(i,n-1);
        if(y!=x){
            p[i-1]=y;
            x=y;
            q[y]=0;
        }
        if(x==0) break;
    }
    for(int i=n-2;i>=1;--i){
        int y=query(0,i);
        if(y!=x){
            p[i+1]=y;
            x=y;
            q[y]=0;
        }
        if(x==0) break;
    }
    /*for(int i=0;i<n;++i){
        printf("%d ",p[i]);
    }
    printf("\n");*/
    int i=0,j=n-1;
    int fi=1,fj=1;
    int k=n-1;
    while(1){
        if(p[i]==0){
            fi=0;
            break;
        }
        if(p[i]==-1) break;
        i++;
    }
    while(1){
        if(p[j]==0){
            fj=0;
            break;
        }
        if(p[j]==-1) break;
        j--;
    }
    //printf("%d %d\n",i,j);
    while(1){
        while(1){
            if(k==0) return p;
            if(q[k]) break;
            k--;
        }
        //printf("%d %d %d\n",i,j,k);
        if(fi && (p[i-1]>p[j+1] || q[p[j+1]] || fj==0)){
            p[i]=k;
            while(1){
                if(p[i]==0){
                    fi=0;
                    break;
                }
                if(p[i]==-1) break;
                i++;
            }
        }
        else if(fj){
            p[j]=k;
            while(1){
                if(p[j]==0){
                    fj=0;
                    break;
                }
                if(p[j]==-1) break;
                j--;
            }
        }
        k--;
    }

}

