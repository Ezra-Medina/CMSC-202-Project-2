/*
Title: Game.cpp
Author: Ezra Medina
Date: 28 February 2025
Desc: CPP file for DoodleGod
*/

//Header
#include "Game.h"
Game::Game(){}

// WORK ON THIS
// Name: StartGame()
// Desc: 1. Loads all recipes into m_elements (by making elements)
//       2. Asks user for their DoodleGod's name
//          (store in m_myDoodleGod as m_myName)
//       3. Adds Fire, Water, Air, and Earth to Doodle God's known element list
//	      (in m_myDoodleGod)
//       4. Manages the game itself including win conditions continually
//         calling the main menu 
// Preconditions - None
// Postconditions - Continually checks to see if player has quit
void Game::StartGame(){

    //variables
    string name;

    //loads game title and recipies
    GameTitle();
    LoadRecipes();

    //inputs the default elements
    m_myDoodleGod.AddElement(m_elements[0]);
    m_myDoodleGod.AddElement(m_elements[1]);
    m_myDoodleGod.AddElement(m_elements[2]);
    m_myDoodleGod.AddElement(m_elements[3]);

    //print and input statement using getline
    cout << "What is the name of your doodle god? " << endl;
    getline(cin, name);

    //sets name in DoodleGod
    m_myDoodleGod.SetName(name);

    //runs mainmenu
    MainMenu();
}

// Name: LoadRecipes
  // Desc - A recipe is what elements are required to merge in order to create a new element
  //        For example, if you merge Fire and Earth, you get Lava.
  //        Loads each recipe from provided file (Must use getline)
  // Preconditions - Requires file with valid element/recipe data
  // Postconditions - m_elements is populated with valid recipe data
void Game::LoadRecipes(){

    //variables
    string name;
    string element1;
    string element2;
    ifstream inputStream;
    
    //Opens text files
    inputStream.open(PROJ2_RECIPES);

    //variable counter
    int counter = 0;

    //while loop
    while((getline(inputStream, name, ',')) && (getline(inputStream, element1, ',')) && (getline(inputStream, element2))){
        Element Recipe = Element(name, element1, element2);
        m_elements[counter] = Recipe;
        counter++;
    }
}

// Name: DisplayMyElements()
// Desc - Displays the current elements
// Preconditions - Player has elements
// Postconditions - Displays a numbered list of elements
void Game::DisplayElements(){
    
    //calls the DoodleGod function for display elements
    m_myDoodleGod.DisplayElements();
}


// Name: MainMenu()
// Desc - Displays and manages menu
// Preconditions - Player has an DoodleGod
// Postconditions - Returns number including exit
int Game::MainMenu(){

    //variables
    int choice = 0;

    //nested do-while loop
    do{
        do{
            //print statements and input statments
            cout << "What would you like to do?" << endl;
            cout << "1. Display Doodle God's Elements" << endl;
            cout << "2. Attempt to Combine Elements" << endl;
            cout << "3. See Score" << endl;
            cout << "4. Quit" << endl;
            cin >> choice;

            //switch statments
            switch(choice){
                case 1:
                    //displays elements if 1
                    DisplayElements();
                    break;
                    

                case 2:
                    //combine elements if 2
                    CombineElements();
                    break;
                
                case 3:
                    //calcs score if 3
                    CalcScore();
                    break;
                
                case 4:
                    //quits if 4
                    cout << "Thank You for playing Doodle God" << endl;
                    break;

                default:
                    //everything else
                    cout << "Invalid Input. Try again. \n" << endl;
        }
        }while(choice < 1 || choice > 4);
    }while(choice != 4);
    cout << endl;
    return 0;
}

// Name: CombineElements()
// Desc - Attempts to combine known elements
// Preconditions - DoodleGod is populated with elements
// Postconditions - May add element to DoodleGod's list of elements
void Game::CombineElements(){

    //variables
    int ingr1 = 0;
    int ingr2 = 0;
    m_myDoodleGod.AddAttempt();

    //gets first element
    RequestElement(ingr1);
    Element element1 = m_myDoodleGod.GetElement(ingr1);
    
    //gets second element
    RequestElement(ingr2);
    Element element2 = m_myDoodleGod.GetElement(ingr2);


    // searches for a recipe that uses both element 1 and element 2
    int search = SearchRecipes(element1.m_name, element2.m_name);

    // if statement that runs if the search is valid and the element doesn't already exist
    if(search != -1 && m_myDoodleGod.CheckElement(m_elements[search]) == false) {
        m_myDoodleGod.AddElement(m_elements[search]);
        cout << element1.m_name << " and " << element2.m_name <<" combine to make " << m_elements[search].m_name << endl;
        cout << "The Doodle God now knows "<< m_elements[search].m_name << endl;
        
    }

    // if statement that runs if the search is valid and the element already exists
    else if(search != -1 && m_myDoodleGod.CheckElement(m_elements[search]) != false){
        cout << "The Doodle God has already combined " << element1.m_name << " and " << element2.m_name << endl;
        m_myDoodleGod.AddRepeat();
    }

    // if statement that runs if the search isn't valid
    if (search == -1){
        cout << "Nothing happened when you tried to combine " << element1.m_name << " and " << element2.m_name << endl;
    }
}

// Name: RequestElement()
// Desc - Asks user to chose an element to try and merge.
//        Checks to make sure value in range
// Preconditions - DoodleGod has elements to try and merge
// Postconditions - Updates choice (pass by reference)
void Game::RequestElement(int &choice){
    //variables
    int elementNum = m_myDoodleGod.GetNumElements();
    

    //do loop
    do{

        //print and input statements
        cout << "Which elements would you like to merge?" << endl;
        cout << "To List known elements, enter -1" << endl;
        cin >> choice;

        //displays elements if choice is 1
        if(choice == -1){
            DisplayElements();
        }
        
        //outputs if choice is valid
        else if(choice >= 1 && choice <= elementNum){

           cout << "Doodle God has chosen an element" << endl;   
        }
        
        //everything else
        else{
            cout << "Invalid input" << endl;

}
}while(choice > elementNum || choice < 1 || choice <= -1);
}

// Name: SearchRecipes()
// Desc - Searches recipes for two strings passed
// Preconditions - m_elements is populated
// Postconditions - Returns int index of matching recipe
int Game::SearchRecipes(string ingr1, string ingr2){
    
    // for loop that searches for a recipe. Returns the index if a recipe found and a -1 if no recipe is found
    for(int i = 0; i < PROJ2_SIZE; i++){

        //if statement that tries to find a recipe
        if ((ingr1 == m_elements[i].m_element1 && ingr2 == m_elements[i].m_element2) || 
            (ingr1 == m_elements[i].m_element2 && ingr2 == m_elements[i].m_element1)){
            return i;
        }
    }
    return -1;
}

// Name: CalcScore()
// Desc - Displays current score for Doodle God
// Preconditions - Doodle God is populated with elements
// Postconditions - None
void Game::CalcScore(){

    //creates scoreboard
    cout << "***The Doodle God***" << endl;
    cout << "The Great Doodle God "<< m_myDoodleGod.GetName() << endl;
    cout << "The Doodle God has tried to combine " << m_myDoodleGod.GetAttempts() << " elements" << endl;
    cout << "The Doodle God has repeated attempts " << m_myDoodleGod.GetRepeats() << " times" << endl;
    cout << "The Doodle God has found " << m_myDoodleGod.GetNumElements() << " out of " << PROJ2_SIZE << " elements"<< endl;
    cout << "The Doodle God has completed " <<  fixed << setprecision(2) << ((double) m_myDoodleGod.GetNumElements()/PROJ2_SIZE) * 100 << " %" << endl;
    cout << "\n";
}
