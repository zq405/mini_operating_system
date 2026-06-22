#include <stdlib.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <climits>
#include <chrono>
#include <thread>
#include <queue>

using namespace std;

struct Process
{
    int id;
    int arrival_time;
    int brust_time;
    int priority;
    int remaining_time;
    int start_time;
    int waiting_time;
    
    Process(int id, int at, int bt,int pri)
    {
        id=id;
        arrival_time=at;
        brust_time=bt;
        priority=pri;
        remaining_time=bt;
        start_time=-1;
        waiting_time=0;
    }
};

void realTimeGanttChart(const vector<pair<int, int>>& gantt, int currentTime=-1)
{
    system("cls");
    cout<<"==========Current==========\n";
    if(gantt.empty())
    {
        cout<<"No process excuted yet.\n";
        return;
    }

    cout<<" ";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"--------";
    }
    cout<<"\n|";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"  p"<<gantt[i].first<<"  |";
    }
    cout<<"\n";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"--------";
    }
    cout<<" \n0";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"        "<<gantt[i].second;
    }
    cout<<"=============================\n";
}

void finalGanttChart(const vector<pair<int,int>>&gantt)
{
    cout<<"\n==========Final Gantt Chart==========\n";
    if(gantt.empty())
    {
        return;
    }
    cout<<" ";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"--------";
    }
    cout<<"\n|";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"  p"<<gantt[i].first<<"  |";
    }
    cout<<"\n";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"--------";
    }
    cout<<" \n0";
    for(size_t i=0;i<gantt.size();i++)
    {
        cout<<"        "<<gantt[i].second;
    }
    cout<<"=============================\n";

}

void printresults(const vector<Process> &processes,const string& algoName)
{
    cout<<"\n============="<<algoName<<"=============\n";
    float totalwaiting=0;
    cout<<left<<setw(10)<<"Process"<<setw(10)<<"Arrival Time"<<setw(10)<<"Brust Time"<<setw(10)<<"Priority"<<setw(10)<<"Start Time"<<setw(10)<<"Waitinf Time"<<endl;
    cout<<string(50,'-')<<endl;

    for(const auto&p:processes)
    {
        totalwaiting+=p.waiting_time;
        cout<<left<<setw(10)<<("P"+ to_string(p.id))<<setw(10)<<p.arrival_time<<setw(10)<<p.brust_time<<setw(10)<<p.priority<<setw(10)<<p.start_time<<setw(10)<<p.waiting_time<<endl;
    }
    cout<<string(50,'-')<<endl;
    cout<<fixed<<setprecision(2);
    cout<<"Average Waiting Time : "<<(totalwaiting/processes.size())<<endl;
    select();

}

void nonpreemptiveSJF(vector<Process> processes)
{
    cout<<"\n\n==========Running Non-Preemptive SJF==========\n";
    int n=processes.size();
    vector<bool> isCompleted(n,false);
    vector<Process> results;
    vector<pair<int,int>> gantt;
    int currentTime=0;
    int completed=0;
    while(completed<n)
    {
        int index=-1;
        int minBrust=INT_MAX;
        cout<<"\n[Time "<<currentTime<<"]Ready processes:";
        bool hasReady=false;
        for(int i=0;i<n;i++)
        {
            if(!isCompleted[i]&&processes[i].arrival_time<=currentTime)
            {
                cout<<"P"<<processes[i].id<<"(Brust ="<<processes[i].brust_time<<" )";
                hasReady=true;
                if(processes[i].brust_time<minBrust)
                {
                    minBrust=processes[i].brust_time;
                    index=i;
                }
            }
        }
        if(!hasReady)
        {
            cout<<"None";
        }
        cout<<endl;
        if(index!=1)
        {
            Process&p=processes[index];
            p.start_time=currentTime;
            p.waiting_time=p.start_time-p.arrival_time;
            cout<<"[Time "<<currentTime<<"]Selected P"<<p.id<<"(Brust ="<<p.brust_time<<", Waiting ="<<p.waiting_time<<")\n";
            for(int t=1;t<=p.brust_time;t++)
            {
                this_thread::sleep_for(chrono::milliseconds(200));
                currentTime++;
                cout<<"   Executing P"<<p.id<<". . . Time : "<<currentTime<<"\n";
            }
            isCompleted[index]=true;
            completed++;
            gantt.push_back({p.id,currentTime});
            results.push_back(p);
            realTimeGanttChart(gantt,currentTime);
        }
        else
        {
            cout<<"[Time "<<currentTime<<"] No process ready, advancing time\n";
            currentTime++;
        }
    }
    finalGanttChart(gantt);
    printresults(results,"Non-Preemptive SJF");
}

void select()
{
    vector<Process> processes;
    cin.ignore();
    cout<<"\nSelect Algorithms or exit";
    cout<<"1. First come first serve\n";
    cout<<"2. Non-Preemptive Shortest Job First\n";
    cout<<"3. Preemptive Shortest Job First\n";
    cout<<"4. Round Robin with Quantum 5\n";
    cout<<"Selection: ";
    int al; //al=algorithm
    switch(al)
    {
        case 1:
            FCFS(processes);
            break;
        case 2:
            nonpreemptiveSJF(processes);
            break;
        case 3:
            preemptiveSJF(processes);
            break;
        case 4:
            roundrobin(processes);
        default:
            cout<<"Please enter the correct number";
    }while(al!=5);
}

int main()
{
    int n,at,bt,pri;
    cout<<"====================================\n";
    cout<<"CPU Scheduling Algorithm Simulator\n";
    cout<<"====================================\n";

    do
    {
        cout<<"Enter number of process (3-10): ";
        cin>>n;
        if(n<3||n>10)
        {
            cout<<"Please enter a number between 3 and 10\n";
        }
    } while (n<3||n>10);

    vector<Process> processes;

    cout<<"Enter Process details\n";
    for(int i=0;i<n;i++)
    {
        cout<<"Process "<<i+1<<" : \n";
        cout<<"Arrival Time : ";
        cin>>at;
        cout<<"Brust Time : ";
        cin>>bt;
        cout<<"Priority : ";
        cin>>pri;
        processes.push_back(Process(i+1,at,bt,pri));
    }
    
    cout<<"=====================================\n";
    cout<<"Process entered : \n";
    cout<<left<<setw(10)<<"Process"<<setw(10)<<"Arrival Time"<<setw(10)<<"Brust Time"<<setw(10)<<"Priority"<<endl;
    for(const auto& p:processes)
    {
        cout<<left<<setw(10)<<("P"+ to_string(p.id))<<setw(10)<<p.arrival_time<<setw(10)<<p.brust_time<<endl;
    }

    select();

    cout<<"\n\n\n";
    return 0;
}