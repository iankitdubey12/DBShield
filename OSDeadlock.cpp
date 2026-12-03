#include<iostream>
#include "OSDeadlock.h"
using namespace std;
void OSDeadlock::deadlockDetection(){
    const int process=2;
    const int resources=2;
    int i,j;
    int allocation[2][2]={{1,0},{0,1}};
    int request[2][2]={{0,1},{0,0}};
    int available[2]={0,0};
    int work[2];
    bool finish[2]={false,false};
    for(i=0;i<resources;i++){
        work[i]=available[i];
    }
    bool found;
    do{
        found=false;
        for(i=0;i<process;i++){
            if(finish[i]==false){
                bool canfin=true;
            for(j=0;j<resources;j++){
             if(request[i][j]>work[j]){
                canfin=false;
                break;
            }
        }
        if(canfin){
            for(j=0;j<resources;j++){
                work[j]+=allocation[i][j];
            }
            finish[i]=true;
            found=true;
        }
      }
    }
  }while(found);
     cout<<"\nDeadlock Detection..."<<endl;
     bool deadlock=false;
     for(i=0;i<process;i++){
        if(!finish[i]){
            cout<<"P "<<i+1<<" is deadlocked"<<endl;
            deadlock=true;
        }
     }
    if(!deadlock){
        cout<<"No deadlock detected!"<<endl;
    }
}
void OSDeadlock::deadlockPrevention(){
    cout<<"\n Deadlock Prevention"<<endl;
    int resource1=1;
    int resource2=2;
    cout<<"\n Resource ordering: R1->R2"<<endl;
    cout<<"\n Transaction must acquire R1 before R2."<<endl;
    cout<<"\n Circular wait is prevented!"<<endl;
}
void OSDeadlock::deadlockAvoidance(){
    int i,j;
    const int process=5;
    const int resources=3;
    int max[5][3]={{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}};
    int allocation[5][3]={{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};
    int need[5][3],available[3]={3,3,2},work[3];
    bool finish[5]={false,false,false,false,false};
    int safeSeq[5];
    int count=0;
    for(i=0;i<process;i++){
        for(j=0;j<resources;j++){
            need[i][j]=max[i][j]-allocation[i][j];
             }
          }
        for(j=0;j<resources;j++){
           work[j]=available[j];
        }
    cout<<"\n Banker's Safety Algorithm"<<endl;
    while(count<process){
        bool found=false;
        for(i=0;i<process;i++){
            if(!finish[i]){
                bool canFinish=true;
                for(j=0;j<resources;j++){
                    if(need[i][j]>work[j]){
                        canFinish=false;
                        break;
                    }
                }
                if(canFinish){
                    for(j=0;j<resources;j++){
                        work[j]+=allocation[i][j];
                    }
                    safeSeq[count]=i;
                    count++;
                    finish[i]=true;
                    found=true;
                }
            }
        }
        if(!found){
            break;
        }
    }
        if(count==process){
            cout<<"System is in Safe State."<<endl;
            cout<<"Safe Sequence"<<endl;
            for(i=0;i<process;i++){
                cout<<"P"<<safeSeq[i];
            if(i!=process-1){
                cout<<"->";
            }
            }
            cout<<endl;
        }
        else{
            cout<<"System is in UnSafe State."<<endl;
            cout<<"No Safe Sequence exists."<<endl;
        }
}
void OSDeadlock::processTermination(){
        cout<<"\n-- Process Termination--";
        int resource1=1;
        int resource2=2;
        cout<<"P1 holds Resource R1."<<endl;
        cout<<"P2 holds Resource R2."<<endl;
        cout<<"\n Deadlock detected between P1 and P2"<<endl;
        cout<<"\n Termination P1..."<<endl;
        cout<<"P1 Terminated successfully."<<endl;
        cout<<"Resource R1 released."<<endl;
        cout<<"\n Resources are now Available."<<endl;
        cout<<"P2 can continue execution."<<endl;
}
void OSDeadlock::resourcePreemption(){
    cout<<"\n--Resource Preemption--"<<endl;
    int resource=2;
    cout<<"P1 is waiting for Resource R2."<<endl;
    cout<<"P2 currently holds Resource R2."<<endl;
    cout<<"\n OS takes Resource R2 from P2"<<endl;
    cout<<"Resource R2 is allocated to P1."<<endl;
    cout<<"\n P1 can now continue execution."<<endl;
    cout<<"Deadlock is resolved."<<endl;
}
void OSDeadlock::rollback(){
    cout<<"\n--Rollback--"<<endl;
    int currentOperation=5;
    int checkpoint=3;
    cout<<"Transaction T1 completed "<<currentOperation<<" Operations "<<endl;
    cout<<"Deadlock detected!"<<endl;
    cout<<"\n Restoring previous checkpoint operation "<<checkpoint<<endl;
    cout<<"Operations after checkpoints are undone"<<endl;
    cout<<"\n Transaction T1 restored successfully."<<endl;
    cout<<"T1 can execute again from operation "<<checkpoint+1<<endl;
}
void OSDeadlock::deadlockRecovery(){
    int ch;
    do{
        cout<<"--Deadlock Recovery--"<<endl;
        cout<<"1. Process Termination"<<endl;
        cout<<"2. Resource Preemption"<<endl;
        cout<<"3. Rollback"<<endl;
        cout<<"0. Back to main menu"<<endl;
        cout<<"Enter your choice:"<<endl;
        cin>>ch;
        switch(ch){
          case 1:processTermination();
                 break;
          case 2:resourcePreemption();
                 break;
          case 3:rollback();
                 break;
          case 0:cout<<"Returning to main menu.."<<endl;
                 break;
          default:cout<<"Invalid Choice!"<<endl;
               }
    }while(ch!=0);
}