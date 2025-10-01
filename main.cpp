//
//  main.cpp
//  CPSC320_FinalProject
//
//  Created by Sarah Verburg on 4/11/24.
//

#include <iostream>
using namespace::std;

// returns generated random varaible (0,1)
double uniform()
{
    double rand = ((double)random() / RAND_MAX);
    return rand;
}

// generated exponental RV using rate value
double exponentialRV(double rate)
{
    double expRv;
    
    expRv =  (-1/rate) * log(uniform());
    return expRv;
}

// returns service time using Gamma (n = 3, rate = 40)
double gammaRV(int n, double rate)
{
    double gamRv;
    double U = uniform();
    
    for( int i = 0; i < n - 1; i++){
        U =  U * uniform();
    }
    
    gamRv =  (-1/rate) * log(U);
    
    return gamRv;
}

// generates arrival rate
double arrivalRate(double t){
    
    const double daysBetweenProjects = 20;
    double rate = (1 / daysBetweenProjects); // lamda

    double arrival = t + exponentialRV(rate);
    return arrival;
}

//
double projectSize(){
    
    // service time per project size
    const int smallTime = 7;
    const int medTime = 14;
    const int largeTime = 28;
    
    double projectSize = uniform();
    double serviceTime;
    
    if(projectSize < .449){
        serviceTime = smallTime;
    }
    else if (projectSize < .8){
        serviceTime = medTime;
    }
    else {
        serviceTime = largeTime;
    }
    
    return serviceTime;
}

double orderingTime(bool type){
    
    // parameters for ordering time
    const int smallN = 8;
    const int smallRate = 8;
    const int largeN = 9;
    const int largeRate = 3;
    
    double orderTime;
    
    // large order size
    if(type){
        orderTime = gammaRV(largeN, largeRate);
    }
    //small order size
    else{
        orderTime = gammaRV(smallN, smallRate);
    }
    
    return orderTime;
}


int main() {
    
    const int close = 365;
    srandom(1234);
    
    // material cost (per item)
    const double screwCost = 0.15;
    const double glueCost = 8;
    const double hardwearCost = 1.5;
    const double woodCost = 20;
    
    double totScrewCost = 15.75;
    double totGlueCost = 24;
    double totHardwearCost = 13.5;
    double totWoodCost = 240;
    
    double totalCost = 0;
    
    //material needed for small project
    const int sScrew = 45;
    const int sGlue = 2;
    const int sHardwear = 9;
    const int sWood = 12;
    
    //material needed for medium project
    const int mScrew = 105;
    const int mGlue = 3;
    const int mHardwear = 21;
    const int mWood = 28;
    
    //material needed for small project
    const int lScrew = 150;
    const int lGlue = 5;
    const int lHardwear = 30;
    const int lWood = 40;

    // material inventory
    double iWood = mWood;
    double iGlue = mGlue;
    double iScrew = mScrew;
    double iHardwear = mHardwear;
    
    int t = 0; // current time
    bool server = true; // if dad is available - true, otherwise false
    int queue = 0;
    int n = 0; //number of customers in system
    int nTot = 0; // total number of customers in system
    
    double projectCost = 0; // cost per project (start with

    double arrival = arrivalRate(t);
    double departure = INFINITY;
    
    bool orderType = false; // true = small order size false = large order size
    double orderTime;
    bool check; // checks if any materials need to be ordered
    
    double serviceTime = 0;
    double wood;
    double glue;
    double screw;
    double hardwear;
    
    // total materials ordered
    double woodTotal = 0;
    double glueTotal = 0;
    double screwTotal = 0;
    double hardwearTotal = 0;
    
    double temp;
    
    while(true){
        // project arrival happens first
        if((arrival < departure) & (arrival < close)){
            t = arrival;
            n ++;
            nTot ++;
            
            serviceTime = projectSize(); // service time from project size
            
            // materials needed for small project
            if(serviceTime == 7){
                wood = sWood;
                glue = sGlue;
                screw = sScrew;
                hardwear = sHardwear;
            }
            // materials needed for medium project
            else if(serviceTime == 14){
                wood = mWood;
                glue = mGlue;
                screw = mScrew;
                hardwear = mHardwear;
            }
            // materials needed for large project
            else{
                wood = lWood;
                glue = lGlue;
                screw = lScrew;
                hardwear = lHardwear;
            }
            
            temp = 0;
            orderTime = 0;
            check = false;
            
            // check inventory of wood
            if(iWood < wood){
                orderType = true;
                check = true;
                temp = wood - iWood; // how much to order
                iWood = iWood + temp; // new inventory
                woodTotal = woodTotal + temp; // total wood ordered
                // get order cost
            }
            
            temp = 0;
            // check inventory of glue
            if(iGlue < glue){
                orderType = false;
                check = true;
                temp = glue - iGlue; // how much to order
                iGlue = iGlue + temp; // new inventory
                glueTotal = glueTotal + temp; // total wood ordered
            }
            
            temp = 0;
            // check inventory of screws
            if(iScrew < screw){
                orderType = false;
                check = true;
                temp = screw - iScrew; // how much to order
                iScrew = iScrew + temp; // new inventory
                screwTotal = screwTotal + temp; // total ordered
            }
            
            temp = 0;
            // check inventory of hardwear
            if(iHardwear < hardwear){
                orderType = false;
                check = true;
                temp = hardwear - iHardwear; // how much to order
                iHardwear = iHardwear + temp; // new inventory
                hardwearTotal = hardwearTotal + temp; // total wood ordered
            }
            
            if(check){
                orderTime = orderingTime(orderType);
            }
            //else order time = 0
            
            if(server){
                departure = t + serviceTime + orderTime;
                
                // depricate inventory when project is started
                iWood = iWood - wood;
                iGlue = iGlue - glue;
                iScrew = iScrew - screw;
                iHardwear = iHardwear - hardwear;
            }
            else{
                queue ++;
            }
            
            // checks to make sure Inventory is up to date
            temp = 0;
            if(iWood < sWood){
                temp = lWood - iWood; // how much to order
                iWood = iWood + temp; // new inventory
                woodTotal = woodTotal + temp; // total wood ordered
            }
            temp = 0;
            if(iGlue < sGlue){
                temp = lGlue - iGlue; // how much to order
                iGlue = iGlue + temp; // new inventory
                glueTotal = glueTotal + temp; // total wood ordered
            }
            temp = 0;
            if(iScrew < sScrew){
                temp = lScrew - iScrew; // how much to order
                iScrew = iScrew + temp; // new inventory
                screwTotal = screwTotal + temp; // total ordered
            }
            temp = 0;
            if(iHardwear < sHardwear){
                temp = lHardwear - iHardwear; // how much to order
                iHardwear = iHardwear + temp; // new inventory
                hardwearTotal = hardwearTotal + temp; // total wood ordered
            }
        
            arrival = arrivalRate(t);
        }
        // project "departure" happens first
        if ((departure < arrival) & (departure <= close)){
            t = departure;
            n--;
            
            if(n>0){
                
                if (queue == 0){
                    server = true;
                }
                else{
                    queue --;
                }
                
                serviceTime = projectSize(); // service time from project size
                departure = t + serviceTime;
            }
            
            if(n==0){
                departure = INFINITY;
            }
        }
        // at close
        if((arrival > close) & (departure > close)){
            
            while(n > 0){
                n--;
                queue ++;
            }
            
            nTot = nTot - queue;
            
            // Total cost per material (starts with cost of inventory)
            totWoodCost = totWoodCost + (woodTotal * woodCost);
            totGlueCost = totGlueCost + (glueTotal * glueCost);
            totScrewCost = totScrewCost + (screwTotal * screwCost);
            totHardwearCost = totHardwearCost + (hardwearTotal * hardwearCost);
            
            // Total cost of materials
            
            totalCost = (totGlueCost + totWoodCost + totScrewCost + totHardwearCost);
            
            // Total cost per project
            projectCost = totalCost / nTot;
            
            cout << "Simulaiton Complete" <<endl;
            cout << endl;
            
            cout << "Total Pojects Completed: " << nTot <<endl;
            cout << endl;
            
            cout << "Total Materials Ordered: " <<endl;
            cout << "Wood: "<< woodTotal <<endl;
            cout << "Glue: "<< glueTotal <<endl;
            cout << "Screws: "<< screwTotal <<endl;
            cout << "Hardwear: "<< hardwearTotal <<endl;
            
            cout << endl;
            cout << "Total Material Cost: $" << totalCost << endl;
            
            cout << endl;
            cout << "Total Cost Per Item:" <<endl;
            cout << "Wood: $"<< totWoodCost <<endl;
            cout << "Glue: $"<< totGlueCost <<endl;
            cout << "Screws: $"<< totScrewCost <<endl;
            cout << "Hardwear: $"<< totHardwearCost <<endl;
            
            cout << endl;
            cout << "Average Cost Per Project: $" << projectCost <<endl;
            
            cout << endl;
            cout << "Pojects not completed: " << queue << endl;
            cout << endl;
            
            break;  //end simulation
        }
    }
    
    return 0;
}
