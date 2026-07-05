#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> perm(int n){
	int t02=query(0,2);
	bool flag=0;
    for(int i0=0;i0<=n-1;i0++){
    	if(i0==t02)continue;
    	for(int i1=0;i1<=n-1;i1++){
    		if(i1==t02||i1==i0)continue;
    		for(int i2=0;i2<=n-1;i2++){
    			if(i2==t02||i2==i1||i2==i0)continue;
    			flag=0;
    			for(int i=0;i<t02;i++){
    				if(i!=i0&&i!=i1&&i!=i2){
    					flag=1;
    					if(i2<i)flag=2,i2=i-1;
    					break;
					}
				}
				if(flag==1)break;
				if(flag==2)continue;
				int t15=query(1,5);
    			for(int i3=0;i3<=n-1;i3++){
    				if(i3==t15||i3==i2||i3==i1||i3==i0)continue;
    				for(int i4=0;i4<=n-1;i4++){
    					if(i4==t15||i4==i3||i4==i2||i4==i1||i4==i0)continue;
    					for(int i5=0;i5<=n-1;i5++){
    						if(i5==t15||i5==i4||i5==i3||i5==i2||i5==i1||i5==i0)continue;
    						flag=0;
    						for(int i=0;i<t15;i++){
    							if(i!=i1&&i!=i3&&i!=i2&&i!=i4&&i!=i5){
    								flag=1;
    								if(i5<i)flag=2,i5=i-1;
    								break;
								}
							}
							if(flag==1)break;
							if(flag==2)continue;
							int t26=query(2,6);
							for(int i6=0;i6<=n-1;i6++){
								if(i6==t26||i6==i5||i6==i4||i6==i3||i6==i2||i6==i1||i6==i0)continue;
								flag=0;
								for(int i=0;i<t26;i++){
    								if(i!=i6&&i!=i3&&i!=i2&&i!=i4&&i!=i5){
    									flag=1;
    									if(i6<i)flag=2,i6=i-1;
    									break;
									}
								}
								if(flag==1)break;
								if(flag==2)continue;
								int t37=query(3,7);
								for(int i7=0;i7<=n-1;i7++){
									if(i7==t37||i7==i6||i7==i5||i7==i4||i7==i3||i7==i2||i7==i1||i7==i0)continue;
									flag=0;
									for(int i=0;i<t37;i++){
    									if(i!=i6&&i!=i3&&i!=i7&&i!=i4&&i!=i5){
    										flag=1;
    										if(i7<i)flag=2,i7=i-1;
    										break;
										}
									}
									if(flag==1)break;
									if(flag==2)continue;
									int t48=query(4,8);
									for(int i8=0;i8<=n-1;i8++){
										if(i8==t48||i8==i7||i8==i6||i8==i5||i8==i4||i8==i3||i8==i2||i8==i1||i8==i0)continue;
										flag=0;
										for(int i=0;i<t48;i++){
    										if(i!=i6&&i!=i8&&i!=i7&&i!=i4&&i!=i5){
    											flag=1;
    											if(i8<i)flag=2,i8=i-1;
    											break;
											}
										}
										if(flag==1)break;
										if(flag==2)continue;
										int t59=query(5,9);
										for(int i9=0;i9<=n-1;i9++){
											if(i9==t59||i9==i8||i9==i7||i9==i6||i9==i5||i9==i4||i9==i3||i9==i2||i9==i1||i9==i0)continue;
											flag=0;
											for(int i=0;i<t59;i++){
    											if(i!=i6&&i!=i8&&i!=i7&&i!=i9&&i!=i5){
    												flag=1;
    												if(i9<i)flag=2,i9=i-1;
    												break;
												}
											}
											if(flag==1)break;
											if(flag==2)continue;
											int t29=query(2,9);
											for(int i=0;i<t29;i++){
    											if(i!=i6&&i!=i8&&i!=i7&&i!=i9&&i!=i5&&i!=i4&&i!=i3&&i!=i2){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t18=query(1,8);
											for(int i=0;i<t18;i++){
    											if(i!=i6&&i!=i8&&i!=i7&&i!=i1&&i!=i5&&i!=i4&&i!=i3&&i!=i2){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t57=query(5,7);
											for(int i=0;i<t57;i++){
    											if(i!=i6&&i!=i7&&i!=i5){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t24=query(2,4);
											for(int i=0;i<t24;i++){
    											if(i!=i2&&i!=i3&&i!=i4){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t79=query(7,9);
											for(int i=0;i<t79;i++){
    											if(i!=i7&&i!=i8&&i!=i9){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t13=query(1,3);
											for(int i=0;i<t13;i++){
    											if(i!=i1&&i!=i2&&i!=i3){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t35=query(3,5);
											for(int i=0;i<t35;i++){
    											if(i!=i3&&i!=i4&&i!=i5){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t46=query(4,6);
											for(int i=0;i<t46;i++){
    											if(i!=i6&&i!=i4&&i!=i5){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t68=query(6,8);
											for(int i=0;i<t68;i++){
    											if(i!=i6&&i!=i7&&i!=i8){
    												flag=1;
    												break;
												}
											}
											if(flag==1)break;
											int t12=query(1,2);
											for(int i=0;i<t12;i++){
    											if(i!=i2&&i!=i1){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t12==i2||t12==i1)break;
											int t23=query(2,3);
											for(int i=0;i<t23;i++){
    											if(i!=i2&&i!=i3){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t23==i2||t23==i3)break;
											int t34=query(3,4);
											for(int i=0;i<t34;i++){
    											if(i!=i4&&i!=i3){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t34==i4||t34==i3)break;
											int t45=query(4,5);
											for(int i=0;i<t45;i++){
    											if(i!=i4&&i!=i5){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t45==i4||t45==i5)break;
											int t56=query(5,6);
											for(int i=0;i<t56;i++){
    											if(i!=i5&&i!=i6){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t56==i6||t56==i5)break;
											int t67=query(6,7);
											for(int i=0;i<t67;i++){
    											if(i!=i6&&i!=i7){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t67==i6||t67==i7)break;
											int t78=query(7,8);
											for(int i=0;i<t78;i++){
    											if(i!=i7&&i!=i8){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t78==i8||t78==i7)break;
											int t89=query(8,9);
											for(int i=0;i<t89;i++){
    											if(i!=i8&&i!=i9){
    												flag=1;
    												break;
												}
											}
											if(flag==1||t89==i8||t89==i9)break;
											return vector<int>{i0.i1,i2,i3,i4,i5,i6,i7,i8,i9};
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
}