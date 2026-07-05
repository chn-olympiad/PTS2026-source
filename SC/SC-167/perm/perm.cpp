#include"perm.h"
#include<vector>
#include<cstdio>
void init(int c,int t){c=c;}
int rmin[30005],lmin[30005];
std::vector<int>ans;
bool nouse[30005];
std::vector<int>pos,touse;
std::vector<int>perm(int n){//return ans;
    for(int i=1;i<=n;i++)lmin[i]=rmin[i]=0,nouse[i-1]=0;
    int pos0=n;
    lmin[0]=rmin[n+1]=n;
    for(int i=1;i<n;i++){//printf("(%d %d)",i+1,n);
        lmin[i]=query(i,n-1);
        if(lmin[i]==0){
            pos0=i;
            break;
        }
    }
    for(int i=n;i>pos0;i--)rmin[i]=query(0,i-2);
    
    // for(int i=1;i<=n;i++)printf("%d ",lmin[i]);puts("");
    // for(int i=1;i<=n;i++)printf("%d ",rmin[i]);puts("");

    ans.clear(),pos.clear(),touse.clear();
    for(int i=1;i<=n;i++)ans.push_back(0);
    for(int i=1;i<=pos0;i++){
        if(lmin[i]!=lmin[i-1])nouse[lmin[i]]=1,ans[i-1]=lmin[i];
    }
    for(int i=pos0+1;i<=n;i++){
        if(rmin[i]!=rmin[i+1])nouse[rmin[i]]=1,ans[i-1]=rmin[i];
    }
    for(int i=1;i<n;i++)if(!nouse[i])touse.push_back(i);
    for(int i=pos0-1,j=pos0+1;i>0||j<=n;){
        if(lmin[i]<rmin[j]){
            if(lmin[i]==lmin[i-1])pos.push_back(i);//,printf("[%d]",i);
            i--;
        }
        else{
            if(rmin[j]==rmin[j+1])pos.push_back(j);//,printf("[,%d]",j);
            j++;
        }
    }
    for(int i=0;i<pos.size();i++)ans[pos[i]-1]=touse[i];
    // for(int i=0;i<n;i++)printf("%d ",ans[i]);puts("");
    return ans;
}