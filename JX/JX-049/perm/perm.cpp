#include "perm.h"

void init(int c,int T){
	return ;
}
std::vector<int> perm(int n){
	std::vector<int> ans(n);
    for(int i=0;i<n;i++)ans[i]=-1;
    int l=0,r=n-1,now=1;
    while(l<r){
        int mid=(l+r)>>1;
        int u=query(l,mid);
        if(!u)l=mid+1;
        else r=mid;
    }
    ans[l]=0;
    int rel=l,rer=l,x=query(0,rer),y=query(rel,n-1),z;
    bool dir=(x==now);//0=left,1=right
    while(rel>0||rer<n-1){
        if(dir){
            l=rer+1,r=n-1;
            while(l<r){
                int mid=(l+r)>>1;
                if(query(rel,mid)==now)l=mid+1;
                else r=mid;
            }
            ans[l]=now,rer=l,now++;
            x=query(0,rer),z=std::min(x,y);
            int i=rel+1;
            while(now<z){
                while(i<rer&&ans[i]!=-1)i++;
                ans[i]=now++;
            }
            if(x==z)dir=1;
            else dir=0;
        }
        else{
            l=0,r=rel-1;
            while(l<r){
                int mid=(l+r+1)>>1;
                if(query(mid,rer)==now)r=mid-1;
                else l=mid;
            }
            ans[l]=now,rel=l,now++;
            y=query(rel,n-1),z=std::min(x,y);
            int i=rel+1;
            while(now<z){
                while(i<rer&&ans[i]!=-1)i++;
                ans[i]=now++;
            }
            if(x==z)dir=1;
            else dir=0;
        }
    }
    return ans;
}
