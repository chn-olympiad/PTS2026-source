#include"perm.h"
void init(int c,int t){return;}
std::vector<int>perm(int n){std::vector<int>A(n);
    bool u[30010];int x,a,b=-1;for(int i=0;i<n;i++)A[i]=u[i]=0;
    for(int i=n-1;;i--,b=a){a=query(0,i-1);if(a^b)A[i]=a,u[a]=1;
        if(a==0){x=i;break;}
    }for(int i=0;i<x;i++,b=a){a=query(i+1,n-1);if(a^b)A[i]=a,u[a]=1;}
    for(int i=0,j=n-1,k=n-1;i!=x||j!=x;)
        if(A[j]>A[i])while(!A[--j]&&j!=x){while(u[k])k--;u[k]=1,A[j]=k;}
        else while(!A[++i]&&i!=x){while(u[k])k--;u[k]=1,A[i]=k;}
    return A;
}