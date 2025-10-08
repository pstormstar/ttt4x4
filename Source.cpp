#include "Header.h"
#include <string>
#include <iostream>
#include <vector>

using namespace std;

marker::marker()
{
   type = ' ';
}

marker::marker(char markerType)
{
   type = markerType;
}

char marker::to_string() const
{
   return type;
}

grid::grid() {
   for (int i = 0; i < 16; i++)
   {
      gridState[i] = NULL;
   }
}

grid::grid(marker firstMarker, int location) : grid()
{
   gridState[location] = new marker(firstMarker);
}

bool grid::addMarker(marker newMarker, int location)
{
   if (location < 0 || location > 15)
   {
      cout << "Marker out of range" << endl;
      return false;
   }
   if (getMarker(location) != NULL)
   {
      cout << "Marker already exists" << endl;
      return false;
   }
   gridState[location] = new marker(newMarker.to_string());
   order.push_back(location);
   return true;
}

string grid::hasWinner() const
{
   for (int i = 0; i < 4; i++)
   {
      if (gridState[4 * i] != NULL &&
         gridState[4 * i + 1] != NULL &&
         gridState[4 * i + 2] != NULL &&
         gridState[4 * i + 3] != NULL)
      {
         if (gridState[4 * i]->to_string() == gridState[4 * i + 1]->to_string() &&
            gridState[4 * i + 1]->to_string() == gridState[4 * i + 2]->to_string() &&
            gridState[4 * i + 2]->to_string() == gridState[4 * i + 3]->to_string())
         {
            string out = { gridState[4 * i]->to_string() };
            return (out + " wins");
         }
      }
      if (gridState[i] != NULL &&
         gridState[4 + i] != NULL &&
         gridState[8 + i] != NULL &&
         gridState[12 + i] != NULL)
      {
         if (gridState[i]->to_string() == gridState[4 + i]->to_string() &&
            gridState[4 + i]->to_string() == gridState[8 + i]->to_string() &&
            gridState[8 + i]->to_string() == gridState[12 + i]->to_string())
         {
            string out = { gridState[i]->to_string() };
            return (out + " wins");
         }
      }
   }
   if (gridState[0] != NULL &&
      gridState[5] != NULL &&
      gridState[10] != NULL &&
      gridState[15] != NULL)
   {
      if (gridState[0]->to_string() == gridState[5]->to_string() &&
         gridState[5]->to_string() == gridState[10]->to_string() &&
         gridState[10]->to_string() == gridState[15]->to_string())
      {
         string out = { gridState[0]->to_string() };
         return (out + " wins");
      }
   }
   if (gridState[3] != NULL &&
      gridState[6] != NULL &&
      gridState[9] != NULL &&
      gridState[12] != NULL)
   {
      if (gridState[3]->to_string() == gridState[6]->to_string() &&
         gridState[6]->to_string() == gridState[9]->to_string() &&
         gridState[9]->to_string() == gridState[12]->to_string())
      {
         string out = {gridState[3]->to_string()};
         return (out + " wins");
      }
   }
   for (int i = 0; i < 16; i++)
   {
      if (gridState[i] == NULL)
      {
         return "In progress";
      }
   }
   return "Tie";
}

string grid::to_string() const
{
   string grid = "";
   for (int i = 0; i < 4; i++)
   {
      for (int j = 0; j < 4; j++)
      {
         if (gridState[i * 4 + j] == NULL)
         {
            grid += " ";
         }
         else {
            grid += gridState[i * 4 + j]->to_string();
         }
         if (j < 3)
         {
            grid += "|";
         }
         else {
            grid += "\n";
         }
      }
      if (i < 3)
      {
         grid += "-+-+-+-\n";
      }
   }
   return grid;
}

char grid::getMarker(int location) const
{
   if (gridState[location] != NULL)
   {
      return gridState[location]->to_string();
   }
   else {
      return NULL;
   }
}

void grid::makeCPUmove(marker CPUplayer)
{
   int move = -1;
   // All ways to win (in priority order)
   int conditions[10][4] = {
      {0,3,1,2},
      {5,6,4,7},
      {9,10,8,11},
      {12,15,13,14},
      {0,12,4,8},
      {5,9,1,13},
      {6,10,2,14},
      {3,15,7,11},
      {0,15,5,10},
      {3,12,6,9}
   }; 
   // Priority spots (corner > center > edge)
   int priority[16] = { 15,12,3,0,5,10,6,9,1,7,8,14,2,4,13,11 };
   int winChances[10] = { 0 }; // 0-3 horizontal 4-7 vertical 8 UL diagonal 9 UR diagonal
   int loseChances[10] = { 0 }; // 0-3 horizontal 4-7 vertical 8 UL diagonal 9 UR diagonal
   // Get markers for entire grid
   char grid[16];
   for (int i = 0; i < 16; i++)
   {
      grid[i] = getMarker(i);
   }
   // Determine how many markers CPU or opponent has on row/column/diagonal (-1 means no win/lose possible)
   for (int i = 0; i < 10; i++)
   {
      for (int j : conditions[i])
      {
         if (grid[j] == CPUplayer.to_string())
         {
            if (winChances[i] != -1)
            {
               winChances[i]++;
            }
            loseChances[i] = -1;
         }
         if ((grid[j] != CPUplayer.to_string()) && (grid[j] != NULL))
         {
            if (loseChances[i] != -1)
            {
               loseChances[i]++;
            }
            winChances[i] = -1;
         }
      }
   }
   // If has 3 in a row, complete it
   for (int i = 0; i < 10; i++)
   {
      if (winChances[i] == 3) // If there's a 3 in a row
      {
         for (int j : conditions[i]) // Find the missing space
         {
            if (grid[j] == NULL) // Play on the mising spot
            {
               addMarker(CPUplayer, j);
               return;
            }
         }
      }
   }
   // If opponent has 3 in a row, block it
   for (int i = 0; i < 10; i++)
   {
      if (loseChances[i] == 3) // If opponent has 3 in a row
      {
         for (int j : conditions[i]) // Find the missing space
         {
            if (grid[j] == NULL) // Play on the mising spot
            {
               addMarker(CPUplayer, j);
               return;
            }
         }
      }
   }
   // Find all 2 in a rows
   vector<int> twoinrowwin;
   vector<int> twoinrowlose;
   for (int i = 0; i < 10; i++)
   {
      if (winChances[i] == 2)
      {
         twoinrowwin.push_back(i);
      }
      if (loseChances[i] == 2)
      {
         twoinrowlose.push_back(i);
      }
   }
   // If there are at least two 2 in a row, mark the first intersection that can make two 3 in a row, if exists
   if (twoinrowwin.size() >= 2) 
   {
      for (int x = 0; x < twoinrowwin.size() - 1; x++)
      {
         for (int y = x + 1; y < twoinrowwin.size(); y++)
         {
            int condition1 = twoinrowwin[x];
            int condition2 = twoinrowwin[y];
            if (((condition1 < 4) && (condition2 >= 4)) ||
               (((condition1 >= 4) && (condition1 < 8)) && !((condition2 >= 4) && (condition2 < 8))) ||
               ((condition1 == 8) && (condition2 == 9)))
            {
               //cout << to_string() << endl;
               for (int i : conditions[condition1])
               {
                  for (int j : conditions[condition2])
                  {
                     if (i == j)
                     {
                        if (grid[i] == NULL)
                        {
                           //cout << "2 in a row win: " << twoinrowwin[0] << " " << twoinrowwin[1] << endl;
                           //cout << to_string() << endl;
                           //cout << "Marker added: " << i << endl;
                           addMarker(CPUplayer, i);
                           return;
                        }
                        else {
                           break;
                        }
                     }
                  }
               }
            }
         }
      }
   }
   // If opponent has at least two 2 in a row, mark the first intersection that can make two 3 in a row, if exists
   if (twoinrowlose.size() >= 2)
   {
      for (int x = 0; x < twoinrowlose.size() - 1; x++)
      {
         for (int y = x + 1; y < twoinrowlose.size(); y++)
         {
            int condition1 = twoinrowlose[x];
            int condition2 = twoinrowlose[y];
            if (((condition1 < 4) && (condition2 >= 4)) ||
               (((condition1 >= 4) && (condition1 < 8)) && !((condition2 >= 4) && (condition2 < 8))) ||
               ((condition1 == 8) && (condition2 == 9)))
            {
               //cout << to_string() << endl;
               for (int i : conditions[condition1])
               {
                  for (int j : conditions[condition2])
                  {
                     if (i == j)
                     {
                        if (grid[i] == NULL)
                        {
                           //cout << "2 in a row lose: " << twoinrowlose[0] << " " << twoinrowlose[1] << endl;
                           //cout << to_string() << endl;
                           //cout << "Marker added: " << i << endl;
                           addMarker(CPUplayer, i);
                           return;
                        }
                        else {
                           break;
                        }
                     }
                  }
               }
            }
         }
      }
   }
   // Otherwise, build on an potential win path (length 2 if first, length 1 if second)
   for (int i = 0; i < 10; i++)
   {
      if (winChances[i] > 0)
      {
         for (int j = 0; j < 4; j++)
         {
            if (grid[conditions[i][j]] == NULL)
            {
               move = conditions[i][j];
               break;
            }
         }
      }
   }
   if (move != -1)
   {
      addMarker(CPUplayer, move);
      return;
   }
   // Otherwise, block a potential lose path
   for (int i = 0; i < 10; i++)
   {
      if (loseChances[i] > 1)
      {
         for (int j = 0; j < 4; j++)
         {
            if (grid[conditions[i][j]] == NULL)
            {
               move = conditions[i][j];
            }
         }
      }
   }
   if (move != -1)
   {
      addMarker(CPUplayer, move);
      return;
   }
   // Otherwise, place any empty spot priority order
   for (int i : priority)
   {
      if (grid[i] == NULL)
      {
         move = i;
         break;
      }
   }
   addMarker(CPUplayer, move);
   return;
}

void grid::makeRandomMove(marker CPUplayer)
{
   int move = rand() % 16;
   while (getMarker(move) != NULL) // Random spot otherwise
   {
      move = rand() % 16;
   }
   addMarker(CPUplayer, move);
}

void grid::clearGrid()
{
   for (int i = 0; i < 16; i++)
   {
      delete gridState[i];
      gridState[i] = NULL;
   }
   order.clear();
}

void grid::getOrder()
{
   bool out = true;
   for (int i : order)
   {
      if (out)
      {
         cout << i << " ";
      }
      out = !out;
   }
   cout << endl;
}