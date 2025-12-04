#include <iostream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window.hpp>

using namespace sf;
using namespace std;

void display_level(RenderWindow& window, char** lvl, Texture& bgTex, Sprite& bgSprite, Texture& blockTexture, Sprite& blockSprite, const int height, const int width, const int cell_size)
{
    window.draw(bgSprite);

    for (int i = 0; i < height; i += 1)
    {
        for (int j = 0; j <= width; j += 1)
        {
            if (lvl[i][j] == '#')
            {
                blockSprite.setPosition(j * cell_size, i * cell_size);
                window.draw(blockSprite);
            }
        }
    }
}

void player_gravity(char** lvl, float& offset_y, float& velocityY, bool& onGround, const float& gravity, float& terminal_Velocity, float& player_x, float& player_y, const int cell_size, const int height, int& Pheight, int& Pwidth)
{
    offset_y = player_y;
    offset_y += velocityY;

    if (offset_y >= 0 && offset_y + Pheight <= (height * cell_size))
    {
        char top_left_up = lvl[(int)(offset_y) / cell_size][(int)(player_x) / cell_size];
        char top_right_up = lvl[(int)(offset_y) / cell_size][(int)(player_x + Pwidth - 1) / cell_size];
        char top_mid_up = lvl[(int)(offset_y) / cell_size][(int)(player_x + Pwidth / 2) / cell_size];

        char bottom_left_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x) / cell_size];
        char bottom_right_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x + Pwidth - 1) / cell_size];
        char bottom_mid_down = lvl[(int)(offset_y + Pheight) / cell_size][(int)(player_x + Pwidth / 2) / cell_size];

        if (velocityY >= 0 && (bottom_left_down == '#' || bottom_mid_down == '#' || bottom_right_down == '#'))
        {
            int block_row = (int)(offset_y + Pheight) / cell_size;
            player_y = (block_row * cell_size) - Pheight;
            onGround = true;
            velocityY = 0;
        }
        else
        {
            player_y = offset_y;
            onGround = false;
        }
    }
    if (!onGround)
    {
        velocityY += gravity;
        if (velocityY > terminal_Velocity)
            velocityY = terminal_Velocity;
    }
}

void Move_Left(char** lvl, float& offset_x, bool& left_collide, float& player_x, float& player_y, const int cell_size, int& Pheight, int& Pwidth, float& velocityY, int speed)
{
    offset_x = player_x;
    offset_x -= speed;

    if (offset_x >= 0)
    {
        if (velocityY < 0)
        {
            player_x = offset_x;
            return;
        }
        else
        {
            char left_mid = lvl[(int)(player_y + Pheight / 2) / cell_size][(int)(offset_x) / cell_size];
            char left_bottom = lvl[(int)(player_y + Pheight - 1) / cell_size][(int)(offset_x) / cell_size];
            char left_top = lvl[(int)(player_y) / cell_size][(int)(offset_x) / cell_size];

            if (left_mid == '#' || left_bottom == '#' || left_top == '#')
            {
                left_collide = true;
                int block_col = (int)(offset_x) / cell_size;
                player_x = (block_col + 1) * cell_size;
            }

            if (!left_collide)
            {
                player_x = offset_x;
            }
        }
    }
}

void Move_Right(char** lvl, float& offset_x, bool& right_collide, float& player_x, float& player_y, const int cell_size, const int width, int& Pheight, int& Pwidth, float& velocityY, int speed)
{
    offset_x = player_x;
    offset_x += speed;

    if (offset_x < (width * cell_size))
    {
        if (velocityY < 0)
        {
            player_x = offset_x;
            return;
        }
        else
        {
            float right_edge_x = offset_x + Pwidth;
            char right_mid = lvl[(int)(player_y + Pheight / 2) / cell_size][(int)(offset_x + Pwidth) / cell_size];
            char right_bottom = lvl[(int)(player_y + Pheight - 1) / cell_size][(int)(offset_x + Pwidth) / cell_size];
            char right_top = lvl[(int)(player_y) / cell_size][(int)(offset_x + Pwidth) / cell_size];

            if (right_mid == '#' || right_top == '#' || right_bottom == '#')
            {
                right_collide = true;
                int block_col = (int)(offset_x + Pwidth) / cell_size;
                player_x = (block_col * cell_size) - Pwidth;
            }
            if (!right_collide)
            {
                player_x = offset_x;
            }

        }
    }
}

void RunAnimation(int& S_animation_counter_idle, int& S_current_frame_index_idle, const int SAnimation_idle, Sprite& skeletonSprite, Texture& skeletonidleTexture, int skeletonW, int skeletonH, int Sframe_idle, const int Sframe_idle_x[], int size)
{
    skeletonSprite.setTexture(skeletonidleTexture);
    S_animation_counter_idle++;

    if (S_animation_counter_idle >= SAnimation_idle)
    {
        S_animation_counter_idle = 0;
        S_current_frame_index_idle = (S_current_frame_index_idle + 1) % Sframe_idle;
    }

    int S_frame_start_x = Sframe_idle_x[S_current_frame_index_idle];
    skeletonSprite.setTextureRect(IntRect(S_frame_start_x, 0, skeletonW, skeletonH));
}

void skeletonMovement(int& S_animation_counter_idle, int& S_current_frame_index_idle, const int SAnimation_idle, Sprite& skeletonSprite, Texture& skeletonidleTexture, Texture& skeletonTexture, int skeletonW, int skeletonH, int Sframe_idle, const int Sframe_idle_x[], int& Smove, int& skeleton_x, int& skeleton_y, bool& skeleton, int& S_animation_counter, int& S_current_frame_index, const int SAnimation, int Sframe, const int Sframe_x[], const int cell_size, int max_right, int min_left, int size1, int size2)
{
    if (Smove % 3 == 0)
    {
        // IDLE STATE
        RunAnimation(S_animation_counter_idle, S_current_frame_index_idle, SAnimation_idle, skeletonSprite, skeletonidleTexture, skeletonW, skeletonH, Sframe_idle, Sframe_idle_x, 3);

        if (S_current_frame_index_idle == Sframe_idle - 1 && S_animation_counter_idle == 0)
        {
            Smove++;
            skeletonSprite.setTexture(skeletonTexture);
        }
    }
    else
    {
    
        // MOVING STATE
        S_animation_counter_idle = 0;
        S_current_frame_index_idle = 0;

        if (skeleton == false)
        {
            skeleton_x += 1;
            skeletonSprite.setScale(-1.25f, 1.65f);
            skeletonSprite.setPosition(skeleton_x + 60, skeleton_y);

            if (skeleton_x >= (max_right * cell_size))
            {
                Smove++;
                skeleton = true; 
            }
        }
        
        // Moving Left 
        else
        {
            skeleton_x -= 1;
            skeletonSprite.setScale(1.25f, 1.65f);
            skeletonSprite.setPosition(skeleton_x, skeleton_y);

            if (skeleton_x <= (min_left * cell_size))
            {
                Smove++;
                skeleton = false;
            }
        }

        RunAnimation(S_animation_counter, S_current_frame_index, SAnimation, skeletonSprite, skeletonTexture, skeletonW, skeletonH, Sframe, Sframe_x, 4);
    }
}

void GhostMovement(Sprite& ghostSprite, bool& ghost, int& ghost_x, int& ghost_y, int Gx1, int Gx2, const int cell_size)
{
	ghostSprite.setPosition(ghost_x, ghost_y);
        if (ghost == false)
        {
            ghost_x += 2;
            ghostSprite.setScale(-1.25f, 1.65f);
            ghostSprite.setPosition(ghost_x + 60, ghost_y);
            if (ghost_x >= (Gx2 * cell_size))
                ghost = true;
        }
        else
        {
            ghost_x -= 2;
            ghostSprite.setScale(1.25f, 1.65f);
            ghostSprite.setPosition(ghost_x, ghost_y);
            if (ghost_x <= (Gx1 * cell_size))
                ghost = false;
        }
}

void JumpAnimation(Sprite& PlayerSprite, Texture& Player_Jump_Texture, Texture& PlayerTexture, bool& is_moving, bool& onGround, int velocityY, int playerW, int playerH, int& animation_counter, const int PAnimation, int& current_frame_index, const int Pframe, const int Pframe_x[], int size)
{
	 if (!onGround) // Jump Animation
        {
            PlayerSprite.setTexture(Player_Jump_Texture);
            if (velocityY < 0) {
                PlayerSprite.setTextureRect(IntRect(0, 0, 40, 64));
            }
            else {
                PlayerSprite.setTextureRect(IntRect(45, 0, 40, 64));
            }
        }
        else
        {
            PlayerSprite.setTexture(PlayerTexture);
            if (is_moving)
            {
                animation_counter++;

                if (animation_counter >= PAnimation)
                {
                    animation_counter = 0;
                    current_frame_index = (current_frame_index + 1) % Pframe;
                }

                int frame_start_x = Pframe_x[current_frame_index];
                PlayerSprite.setTextureRect(IntRect(frame_start_x, 0, playerW, playerH));
            }
            else
            {
                current_frame_index = 0;
                animation_counter = 0;
                PlayerSprite.setTextureRect(IntRect(0, 0, 34, 42));
            }
        }
}
bool spacepress() 
{
    return Keyboard::isKeyPressed(Keyboard::Space) ||
           Keyboard::isKeyPressed(Keyboard::W) ||
           Keyboard::isKeyPressed(Keyboard::S);


}

void sucker(float player_x, float player_y,int playerWidth, int playerHeight,bool facingRight, int aimDir, Sprite& suck1, Texture& texRight, Texture& texUp, Texture& texDown, RenderWindow& window)
{
    if (!spacepress()) return;

    float gap = 25.0f;
    float beamx = player_x;
    float beamy = player_y;

    if (aimDir == 0) // horizontal
    {
        //suck1.setTexture(texRight);   // use right texture

        if (facingRight)
        {
            beamx = player_x + playerWidth + gap;
        }
        else
        {
            beamx = player_x - 15-playerWidth;
        }
        beamy = player_y + 5 + playerHeight / 2.0f;

        suck1.setScale(3.0f * (facingRight ? 1.f : -1.f), 3.0f);
    }
    else if (aimDir == 1) // up
    {
        //suck1.setTexture(texUp);
        beamx = player_x + playerWidth / 2.0f;
        beamy = player_y - gap;
        suck1.setScale(3.0f, 3.0f);
    }
    else if (aimDir == 2) // down
    {
        //suck1.setTexture(texDown);
        beamx = player_x + playerWidth / 2.0f;
        beamy = player_y + playerHeight + gap;
        suck1.setScale(3.0f, 3.0f);
    }
    suck1.setPosition(beamx, beamy);
    window.draw(suck1);
}
void GenerateLevel(int level, char** lvl, int height, int width)
{
    for (int i = 0; i < height; i++) 
    {
        for (int j = 0; j <= width; j++) 
        {
            lvl[i][j] = '.';
        }
    }

    if (level == 1)
    {
        for (int i = 0; i < height; i++)
    	{
		for (int j = 0; j <= width; j++)
		{
		    if (i == 3 || i == 11) 
		    {
		        if ((j <= 5) || (j >= 12))
		            lvl[i][j] = '#';
		        else
		            lvl[i][j] = '.';
		    }
		    else if (i == 3)
		    {
		        if ((j >= 0 && j <= 3) || (j >= 14 && j <= 17))
		            lvl[i][j] = '#';
		        else
		            lvl[i][j] = '.';
		    }
		    else if (i == 5 || i == 9) 
		    {
		        if (j >= 7 && j <= 10)
		            lvl[i][j] = '#';
		        else
		            lvl[i][j] = '.';
		    }
		    else if (i == 7) 
		    {
		        if ((j >= 2 && j <= 7) || (j >= 10 && j <= 15))
		            lvl[i][j] = '#';
		        else
		            lvl[i][j] = '.';
		    }
		    else if (i == 13) 
		    {

		        lvl[i][j] = '#';
		    }
		    else

		        lvl[i][j] = '.';

		}

    	}
    }
    else if (level == 2)
    {
    	for (int i = 0; i < height; i++) 
    	{
		lvl[i][0] = '#';          
		lvl[i][width] = '#';  
	}
	for (int j = 0; j <= width; j++) 
	{
		lvl[height - 1][j] = '#';
	}
 
        if (rand() % 2 == 0)
        {
        	int random = rand() % 2;
        	for (int i = 0; i < height; i++)
        	{
        		for (int j = 0; j < width; j++)
        		{	
        			if ((i >= 2 && i <= 11) && (i == j-1))
        			{
        				lvl[i][j] = '#';
        			}
        			if (random == 0)
        			{
        				if (i == 11)
        				{
        					if ( j >= 0 && j <= 7)
        						lvl[i][j] = '#';
        					else if ( j >= 13 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 9) 
        				{
        					if ( j >= 0 && j <= 5)
        						lvl[i][j] = '#';
        					else if ( j >= 14 && j <= 17)
        						lvl[i][j] = '#';
        				}
        				if (i == 7)
        				{
        					if (j >= 0 && j <= 2)
        						lvl[i][j] = '#';
        					else if (j >= 13 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 5)
        				{
        					if (j >= 12 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 2)
        				{
        					if ( j >= 0 && j <= 3)
							lvl[i][j] = '#';
						else if ( j >= 13 && j <= 17)
							lvl[i][j] = '#';
					}
					
        			}
        			else
        			{
        				if (i == 11)
        				{
        					if ( j >= 0 && j <= 5)
        						lvl[i][j] = '#';
        					else if ( j >= 7 && j <= 9)
        						lvl[i][j] = '#';
        					else if (j >= 15 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 9) 
        				{
        					if ( j >= 0 && j <= 7)
        						lvl[i][j] = '#';
        					else if (j >= 14 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 7)
        				{
        					if (j >= 0 && j <= 4)
        						lvl[i][j] = '#';
        					else if (j >= 13 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 5)
        				{
        					if (j >= 12 && j <= 16)
        						lvl[i][j] = '#';
        					else if  (j >= 0 && j <= 2)
        						lvl[i][j] = '#';
        				}
        				if (i == 2)
        				{
        					if ( j >= 0 && j <= 3)
							lvl[i][j] = '#';
						else if ( j >= 8 && j <= 17)
							lvl[i][j] = '#';
					}
        			}
        		}
        	}
        }
        else 
        {
        	int random = rand() % 2;
        	for (int i = 0; i < height; i++)
        	{
        		for (int j = 0; j < width; j++)
        		{	
        			if ((i >= 2 && i <= 11) && ((i + j) == width - 1 ))
        			{
        				lvl[i][j] = '#';
        			}
        			if (random == 0)
        			{
        				if (i == 11)
        				{
        				       if ( j >= 10 && j <= 17)
        						lvl[i][j] = '#';
        				}
        				if (i == 9) 
        				{
        					if ( j >= 0 && j <= 4)
        						lvl[i][j] = '#';
        					else if ( j >= 12 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if ( i == 7) 
        				{
        					if ( j >= 0 && j <= 2)
        						lvl[i][j] = '#';
        				}
        				if ( i == 5) 
        				{
        					if ( j >= 0 && j <= 4)
        						lvl[i][j] = '#';
        				}
        				if (i == 2)
        				{
        					if ( j >= 0 && j <= 10)
							lvl[i][j] = '#';
						else if ( j >= 15 && j <= 17)
							lvl[i][j] = '#';
					}
					
        			}
        			else
        			{
        				if (i == 11)
        				{
        					if ( j >= 0 && j <= 5)
        						lvl[i][j] = '#';
        					else if ( j >= 9 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 9) 
        				{
        					if ( j >= 0 && j <= 4)
        						lvl[i][j] = '#';
        					else if ( j >= 10 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 5)
        				{
        					if ( j >= 0 && j <= 8)
							lvl[i][j] = '#';
					}
        				if (i == 7)
        				{
        					if ( j >= 0 && j <= 2)
        						lvl[i][j] = '#';
        					else if ( j >= 13 && j <= 16)
        						lvl[i][j] = '#';
        				}
        				if (i == 2)
        				{
        					if ( j >= 0 && j <= 10)
							lvl[i][j] = '#';
					}
        			}
        		}
        	}
        }
     }
}


int main()
{
    int aimDir = 0;
    // Sucker textures
    Texture texRight, texUp, texDown;
    texRight.loadFromFile("suck1.png");
    texUp.loadFromFile("image1.png");
    texDown.loadFromFile("image1d.png");

    // Single sucker sprite
    Sprite suckerSpr(texRight);
    unsigned int w1 = texRight.getSize().x;
    unsigned int h1 = texRight.getSize().y;
    suckerSpr.setOrigin(w1 / 2.0f, h1 / 2.0f);
    
    bool facingRight = false;
    
    // Above variables for vaccum
    int player;
    cout << "Enter Player choice (1 or 2): ";
    cin >> player;
    
    srand(time(NULL));

    int lifes = 10;
    Texture bgTex;
    Sprite bgSprite;
    Texture blockTexture;
    Sprite blockSprite;
    Texture ghostTexture;
    Sprite ghostSprite1;
    Sprite ghostSprite2;
    Sprite ghostSprite3;
    Sprite ghostSprite4;
    Sprite skeletonSprite1;
    Sprite skeletonSprite2;
    Sprite skeletonSprite3;
    Sprite skeletonSprite4;
    Texture skeletonTexture;
    Texture skeletonidleTexture;

    bgTex.loadFromFile("Data/bg.png");
    Vector2u bgSize = bgTex.getSize(); 
    bgSprite.setTexture(bgTex);
    bgSprite.setTextureRect(IntRect(0, 0, 1136, 896));      
    bgSprite.setPosition(0, 0);

    RenderWindow window(VideoMode(bgSize.x, bgSize.y), "Tumble-POP", Style::Resize);
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);

    //level specifics
    const int cell_size = 64;
    const int height = bgSize.y / cell_size;
    const int width = bgSize.x / cell_size;
    char** lvl;

    blockTexture.loadFromFile("Data/block1.png");
    blockSprite.setTexture(blockTexture);
    blockSprite.setScale(1.0f, 1.0f);

    //Music initialisation
    Music lvlMusic;

    lvlMusic.openFromFile("Data/mus.ogg");
    lvlMusic.setVolume(20);
    lvlMusic.play();
    lvlMusic.setLoop(true);

    //player data
    float player_x = 0;
    float player_y = 50;
    float speed = 5;

    const float jumpStrength = -22; // Initial jump velocity
    const float gravity = 1;  // Gravity acceleration

    bool isJumping = false;  // Track if jumping

    bool up_collide = false;
    bool left_collide = false;
    bool right_collide = false;

    Texture PlayerTexture;
    Texture Player_Jump_Texture;
    Sprite PlayerSprite;

    bool onGround = false;

    float offset_x = 0;
    float offset_y = 0;
    float velocityY = 0;

    float terminal_Velocity = 20;

    int PlayerHeight = 62;
    int PlayerWidth = 47;

    bool up_button = false;

    char top_left = '\0';
    char top_right = '\0';
    char top_mid = '\0';

    char left_mid = '\0';
    char right_mid = '\0';

    char bottom_left = '\0';
    char bottom_right = '\0';
    char bottom_mid = '\0';

    char bottom_left_down = '\0';
    char bottom_right_down = '\0';
    char bottom_mid_down = '\0';

    char top_right_up = '\0';
    char top_mid_up = '\0';
    char top_left_up = '\0';

    int playerW = 32;
    int playerH = 42;

    const int Pframe_x[] = { 37, 71, 104, 136 }; // For player
    const int Pframe = 4;
    const int PAnimation = 6;

    int animation_counter = 0;
    int current_frame_index = 0;

    if (player == 1)
    {
        PlayerTexture.loadFromFile("Data/players.png");
        Player_Jump_Texture.loadFromFile("Data/PlayerJump.png");
        PlayerSprite.setTexture(PlayerTexture);
        PlayerSprite.setTextureRect(IntRect(0, 0, 34, 42));
    }
    else if (player == 2)
    {
        PlayerTexture.loadFromFile("Data/players2.png");
        Player_Jump_Texture.loadFromFile("Data/Player2Jump.png");
        PlayerSprite.setTexture(PlayerTexture);
        PlayerSprite.setTextureRect(IntRect(0, 0, 34, 42));
    }

    PlayerSprite.setScale(1.8f, 1.47f);
    PlayerSprite.setPosition(player_x, player_y);

    ghostTexture.loadFromFile("Data/Ghosts.png");
    ghostSprite1.setTexture(ghostTexture);
    ghostSprite1.setTextureRect(IntRect(0, 0, 48, 35));
    ghostSprite2.setTexture(ghostTexture);
    ghostSprite2.setTextureRect(IntRect(0, 0, 48, 35));
    ghostSprite3.setTexture(ghostTexture);
    ghostSprite3.setTextureRect(IntRect(0, 0, 48, 35));
    ghostSprite4.setTexture(ghostTexture);
    ghostSprite4.setTextureRect(IntRect(0, 0, 48, 35));
    ghostSprite1.setScale(1.25f, 1.65f);
    ghostSprite2.setScale(1.25f, 1.65f);
    ghostSprite3.setScale(1.25f, 1.65f);
    ghostSprite4.setScale(1.25f, 1.65f);
    
    int Gx11 = 7, Gx12 = 10, Gy1 = 4;
    int Gx21 = 0, Gx22 = 17, Gy2 = 12;
    int Gx31 = 10, Gx32 = 15, Gy3 = 6;
    int Gx41 = 2, Gx42 = 7, Gy4 = 6;

    int ghost1_x = Gx11 * cell_size;
    int ghost1_y = Gy1 * cell_size;
    int ghost2_x = Gx21 * cell_size;
    int ghost2_y = Gy2 * cell_size;
    int ghost3_x = Gx31 * cell_size;
    int ghost3_y = Gy3 * cell_size;
    int ghost4_x = Gx41 * cell_size;
    int ghost4_y = Gy4 * cell_size;

    bool ghost1 = false;
    bool ghost2 = false;
    bool ghost3 = false;
    bool ghost4 = false;

    const int Gframe_x[] = { 0, 48, 96, 144 }; // For Ghost
    const int Gframe = 4;
    const int GAnimation = 6;

    int G_animation_counter = 0;
    int G_current_frame_index = 0;

    int ghostW = 48;
    int ghostH = 35;

    int skeletonW = 32;
    int skeletonH = 40;

    bool skeleton1 = false;
    bool skeleton2 = false;
    bool skeleton3 = false;
    bool skeleton4 = false;

    const int Sframe_x[] = { 0, 34, 65, 100 }; // For Skeleton moving
    const int Sframe = 4;
    const int SAnimation = 10;


    int S_animation_counter1 = 0, S_current_frame_index1 = 0;
    int S_animation_counter2 = 0, S_current_frame_index2 = 0;
    int S_animation_counter3 = 0, S_current_frame_index3 = 0;
    int S_animation_counter4 = 0, S_current_frame_index4 = 0;

    const int Sframe_idle_x[] = { 0, 45, 85 }; // For Skeleton idle
    const int Sframe_idle = 3;
    const int SAnimation_idle = 40;

    int S_animation_counter_idle1 = 0, S_current_frame_index_idle1 = 0;
    int S_animation_counter_idle2 = 0, S_current_frame_index_idle2 = 0;
    int S_animation_counter_idle3 = 0, S_current_frame_index_idle3 = 0;
    int S_animation_counter_idle4 = 0, S_current_frame_index_idle4 = 0;

    int Smove1 = 0, x11 = 0, x12 = 5, y1 = 2;
    int Smove2 = 0, x21 = 12, x22 = 17, y2 = 2;
    int Smove3 = 0, x31 = 7, x32 = 10, y3 = 8;
    int Smove4 = 0, x41 = 0, x42 = 17, y4 = 12;

    skeletonTexture.loadFromFile("Data/Skeleton.png");
    skeletonidleTexture.loadFromFile("Data/skeleton_idle.png");
    skeletonSprite1.setTexture(skeletonTexture);
    skeletonSprite1.setTextureRect(IntRect(0, 0, 32, 40));
    skeletonSprite1.setScale(1.25f, 1.65f);
    skeletonSprite2.setTexture(skeletonTexture);
    skeletonSprite2.setTextureRect(IntRect(0, 0, 32, 40));
    skeletonSprite2.setScale(1.25f, 1.65f);
    skeletonSprite3.setTexture(skeletonTexture);
    skeletonSprite3.setTextureRect(IntRect(0, 0, 32, 40));
    skeletonSprite3.setScale(1.25f, 1.65f);
    skeletonSprite4.setTexture(skeletonTexture);
    skeletonSprite4.setTextureRect(IntRect(0, 0, 32, 40));
    skeletonSprite4.setScale(1.25f, 1.65f);

    int skeleton1_x = x11 * cell_size;
    int skeleton1_y = y1 * cell_size;
    int skeleton2_x = x21 * cell_size;
    int skeleton2_y = y2 * cell_size;
    int skeleton3_x = x31 * cell_size;
    int skeleton3_y = y3 * cell_size;
    int skeleton4_x = x41 * cell_size;
    int skeleton4_y = y4 * cell_size;
    
    //POWERUPS
    bool powerAvailed = false;
    
    Sprite Speed;
    Texture speedT;
    speedT.loadFromFile("Data/Speed.png");
    Speed.setTexture(speedT);
    Speed.setScale(2.5f,2.5f);
    
    int speed_x = 0 * cell_size;
    int speed_y = 12 * cell_size;
    
    int speedW = 35;
    int speedH = 35;
    
    //creating level array
    lvl = new char* [height];
    for (int i = 0; i < height; i += 1)
    {
        lvl[i] = new char[width + 1];
    }
    
    int currentlvl = 1;
    GenerateLevel(currentlvl, lvl, height, width);


    Event ev;
    //main loop
    while (window.isOpen())
    {

        while (window.pollEvent(ev))
        {
            if (ev.type == Event::Closed)
            {
                window.close();
            }

            if (ev.type == Event::KeyPressed)
            {
            	if (Keyboard::isKeyPressed(Keyboard::N))
       	 	{
		    currentlvl++; 
		    
		    GenerateLevel(currentlvl, lvl, height, width);

		    player_x = 100;
		    player_y = 50;
		    velocityY = 0; 


		    sleep(milliseconds(200)); 
        	}
            }

        }

        if (lifes <= 0)
            window.close();

        //pressing escape to close
        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }
    
		// Default: horizontal (left/right)
		aimDir = 0;

			// Up
		if (Keyboard::isKeyPressed(Keyboard::W))
		{
    			aimDir = 1;
		}
		// Down
		else if (Keyboard::isKeyPressed(Keyboard::S))
		{
		    aimDir = 2;
		}


        window.clear();

        bool is_moving = Keyboard::isKeyPressed(Keyboard::Left) || Keyboard::isKeyPressed(Keyboard::Right);

        // LEFT movement
        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
            Move_Left(lvl, offset_x, left_collide, player_x, player_y, cell_size, PlayerHeight, PlayerWidth, velocityY, speed);
            PlayerSprite.setScale(1.8f, 1.47f);
            left_collide = false;
        }

        // RIGHT movement
        if (Keyboard::isKeyPressed(Keyboard::Right))
        {
            Move_Right(lvl, offset_x, right_collide, player_x, player_y, cell_size, width, PlayerHeight, PlayerWidth, velocityY, speed);
            PlayerSprite.setScale(-1.8f, 1.47f);
            right_collide = false;
        }

        // JUMPING
        if (Keyboard::isKeyPressed(Keyboard::Up) && onGround)
        {
            velocityY = jumpStrength;
            onGround = false;
        }

        // Ghost Animation
        G_animation_counter++;

        if (G_animation_counter >= GAnimation)
        {
            G_animation_counter = 0;
            G_current_frame_index = (G_current_frame_index + 1) % Gframe;
        }

        int G_frame_start_x = Gframe_x[G_current_frame_index];
        ghostSprite1.setTextureRect(IntRect(G_frame_start_x, 0, ghostW, ghostH));
        ghostSprite2.setTextureRect(IntRect(G_frame_start_x, 0, ghostW, ghostH));
        ghostSprite3.setTextureRect(IntRect(G_frame_start_x, 0, ghostW, ghostH));
        ghostSprite4.setTextureRect(IntRect(G_frame_start_x, 0, ghostW, ghostH));

        display_level(window, lvl, bgTex, bgSprite, blockTexture, blockSprite, height, width, cell_size);

        player_gravity(lvl, offset_y, velocityY, onGround, gravity, terminal_Velocity, player_x, player_y, cell_size, height, PlayerHeight, PlayerWidth);

	JumpAnimation(PlayerSprite, Player_Jump_Texture, PlayerTexture, is_moving, onGround, velocityY, playerW, playerH, animation_counter, PAnimation, current_frame_index, Pframe, Pframe_x, 4);
	
        //Ghost Movement
       
	GhostMovement(ghostSprite1,  ghost1, ghost1_x, ghost1_y, Gx11, Gx12, cell_size);
	
	GhostMovement(ghostSprite2,  ghost2, ghost2_x, ghost2_y, Gx21, Gx22, cell_size);
	
	GhostMovement(ghostSprite3,  ghost3, ghost3_x, ghost3_y, Gx31, Gx32, cell_size);
	
	GhostMovement(ghostSprite4,  ghost4, ghost4_x, ghost4_y, Gx41, Gx42, cell_size);
	
        //Ghost collison

        if (player_x < ghost1_x + ghostW && player_x + PlayerWidth > ghost1_x && player_y < ghost1_y + ghostH && player_y + PlayerHeight > ghost1_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

        if (player_x < ghost2_x + ghostW && player_x + PlayerWidth > ghost2_x && player_y < ghost2_y + ghostH && player_y + PlayerHeight > ghost2_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

        if (player_x < ghost3_x + ghostW && player_x + PlayerWidth > ghost3_x && player_y < ghost3_y + ghostH && player_y + PlayerHeight > ghost3_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

        if (player_x < ghost4_x + ghostW && player_x + PlayerWidth > ghost4_x && player_y < ghost4_y + ghostH && player_y + PlayerHeight > ghost4_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

        //Skeleton Movement & Animation
        skeletonSprite1.setPosition(skeleton1_x, skeleton1_y);
        skeletonMovement(S_animation_counter_idle1, S_current_frame_index_idle1, SAnimation_idle, skeletonSprite1, skeletonidleTexture, skeletonTexture, skeletonW, skeletonH, Sframe_idle, Sframe_idle_x, Smove1, skeleton1_x, skeleton1_y, skeleton1, S_animation_counter1, S_current_frame_index1, SAnimation, Sframe, Sframe_x, cell_size, x12, x11, 3, 4);

        skeletonSprite2.setPosition(skeleton2_x, skeleton2_y);
        skeletonMovement(S_animation_counter_idle2, S_current_frame_index_idle2, SAnimation_idle, skeletonSprite2, skeletonidleTexture, skeletonTexture, skeletonW, skeletonH, Sframe_idle, Sframe_idle_x, Smove2, skeleton2_x, skeleton2_y, skeleton2, S_animation_counter2, S_current_frame_index2, SAnimation, Sframe, Sframe_x, cell_size, x22, x21, 3, 4);

        skeletonSprite3.setPosition(skeleton3_x, skeleton3_y);
        skeletonMovement(S_animation_counter_idle3, S_current_frame_index_idle3, SAnimation_idle, skeletonSprite3, skeletonidleTexture, skeletonTexture, skeletonW, skeletonH, Sframe_idle, Sframe_idle_x, Smove3, skeleton3_x, skeleton3_y, skeleton3, S_animation_counter3, S_current_frame_index3, SAnimation, Sframe, Sframe_x, cell_size, x32, x31, 3, 4);
        if (Smove3 == 5)
        {
            y3 = 6;
            x31 = 10;
            x32 = 15;
            skeleton3_x = x31 * cell_size;
    	    skeleton3_y = y3 * cell_size;
        }

        skeletonSprite4.setPosition(skeleton4_x, skeleton4_y);
        skeletonMovement(S_animation_counter_idle4, S_current_frame_index_idle4, SAnimation_idle, skeletonSprite4, skeletonidleTexture, skeletonTexture, skeletonW, skeletonH, Sframe_idle, Sframe_idle_x, Smove4, skeleton4_x, skeleton4_y, skeleton4, S_animation_counter4, S_current_frame_index4, SAnimation, Sframe, Sframe_x, cell_size, x42, x41, 3, 4);
        if (Smove4 == 5)
        {
            y4 = 10;
            x41 = 10;
            x42 = 15;
            skeleton4_x = x41 * cell_size;
    	    skeleton4_y = y4 * cell_size;
        }

        // Skeleton Collision
        if (player_x < skeleton1_x + skeletonW && player_x + PlayerWidth > skeleton1_x && player_y < skeleton1_y + skeletonH && player_y + PlayerHeight > skeleton1_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

        if (player_x < skeleton2_x + skeletonW && player_x + PlayerWidth > skeleton2_x && player_y < skeleton2_y + skeletonH && player_y + PlayerHeight > skeleton2_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

        if (player_x < skeleton3_x + skeletonW && player_x + PlayerWidth > skeleton3_x && player_y < skeleton3_y + skeletonH && player_y + PlayerHeight > skeleton3_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

        if (player_x < skeleton4_x + skeletonW && player_x + PlayerWidth > skeleton4_x && player_y < skeleton4_y + skeletonH && player_y + PlayerHeight > skeleton4_y)
        {
            lifes -= 1;
            player_x = 50;
            player_y = 50;
        }

	//POWERUP Collision
	if (player_x < speed_x + speedW && player_x + PlayerWidth > speed_x && player_y < speed_y + speedH && player_y + PlayerHeight > speed_y)
        {
            speed *= 2;
            powerAvailed = true;
        }
	/*
        if (PlayerSprite.getScale().x < 0)
        {
            PlayerSprite.setPosition(player_x + (32 * 1.8f), player_y);
        }
        else
        {
            PlayerSprite.setPosition(player_x, player_y);
        }
        */
        window.draw(PlayerSprite);


	if (!powerAvailed)
	{
		Speed.setPosition(speed_x, speed_y);
		window.draw(Speed);
	}
	
	if (facingRight)  
    	{
        	PlayerSprite.setScale(1.8f, 1.47f);  // Normal = faces LEFT (your original)
        	PlayerSprite.setPosition(player_x + (32 * 1.8f), player_y);
        	PlayerSprite.setOrigin(0, 0);
        	facingRight = false;
    	}
    	
    	if (!facingRight)  
    	{
    		PlayerSprite.setScale(-1.8f, 1.47f);  //   flipped to face RIGHT
    		PlayerSprite.setPosition(player_x, player_y);
    		PlayerSprite.setOrigin(0, 0);
      		facingRight = true;
	}
        window.draw(ghostSprite1);
        window.draw(ghostSprite2);
        window.draw(ghostSprite3);
        window.draw(ghostSprite4);
        window.draw(skeletonSprite1);
        window.draw(skeletonSprite2);
        window.draw(skeletonSprite3);
        window.draw(skeletonSprite4);
        
        sucker(player_x, player_y, PlayerWidth, PlayerHeight,facingRight, aimDir, suckerSpr, texRight, texUp, texDown, window);
        
        window.display();
    }

    //stopping music and deleting level array
    lvlMusic.stop();
    for (int i = 0; i < height; i++)
    {
        delete[] lvl[i];
    }
    delete[] lvl;

    return 0;
}
