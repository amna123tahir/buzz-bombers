#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib> // For random number generation
#include <ctime>   // To seed random number generator

using namespace std;
using namespace sf;

// Initializing Dimensions.
// resolutionX and resolutionY determine the rendering resolution.

const int resolutionX = 960;
const int resolutionY = 640;
const int boxPixelsX = 32;
const int boxPixelsY = 32;
const int gameRows = resolutionX / boxPixelsX; // Total rows on grid
const int gameColumns = resolutionY / boxPixelsY; // Total columns on grid

// Initializing GameGrid.
int gameGrid[gameRows][gameColumns] = {};

void drawPlayer(RenderWindow& window, float& player_x, float& player_y, Sprite& playerSprite);
void moveBullet(float& bullet_y, bool& bullet_exists, Clock& bulletClock);
void drawBullet(RenderWindow& window, float& bullet_x, float& bullet_y, Sprite& bulletSprite);
/////////////////////////////////////////////////////////////////////////////
//                                                                         //
// Write your functions declarations here. Some have been written for you. //
//                                                                         //
/////////////////////////////////////////////////////////////////////////////
bool showMenu(RenderWindow& window, Sprite& backgroundSprite, Font& font1, Font& font2, Font& font3);
void movePlayer(float& player_x, Sprite& playerSprite); // fucntion move the player (spraycan) left and right
void shootBullet(float& bullet_x, float& bullet_y, bool& bullet_exists, bool& isSpacePressed, float player_x, float player_y, int& bulletCount, int& countdown);// fucntion to shoot bullet when spacebar is pressed
void moveBees(float bee_x[], float bee_y[], int beeDirection[], int numBees, float honeycomb_x[], float honeycomb_y[], int honeycombCount, int& beereachedbottom);
bool checkBulletCollision(float bullet_x, float bullet_y, float bee_x[], float bee_y[], bool bee_alive[], int beeIndex, int& score); 
void spawnHoneycomb(float honeycomb_x[], float honeycomb_y[], int& honeycombCount);
void spawnBees(float bee_x[], float bee_y[], int beeDirection[], int& numBees, bool& firstBeeKilled, bool (&bee_alive)[20], int& totalBeesSpawned);
void drawLives(RenderWindow& window, int playerLives, Sprite& playerSprite, int countdown); // Function to draw the lives on screen
void moveHummingbird(float& hummingbird_x, float& hummingbird_y, float hummingbird_speed);
void checkHummingbirdCollisionWithHoneycomb(float hummingbird_x, float hummingbird_y, float honeycomb_x[], float honeycomb_y[], int& honeycombCount, int& score);
bool checkBulletCollisionWithHummingbird(float bullet_x, float bullet_y, float hummingbird_x, float hummingbird_y, bool& hummingbird_active, int& hummingbirdHitCount, bool& hummingbirdOnCooldown,Clock& hummingbirdLeaveClock);
void displayLevelCompleted(RenderWindow& window, Font& font, Sprite& backgroundSprite, Clock& delayClock);
bool areAllBeesKilled(bool bee_alive[], int totalBees);

int main()
{
    srand(time(0));

    // Declaring RenderWindow.
    RenderWindow window(VideoMode(resolutionX, resolutionY), "Buzz Bombers", Style::Close | Style::Titlebar);
    // Load resources
    // background 
    Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
        std::cerr << "Error loading background image\n";
        return -1;
    }
    Sprite backgroundSprite(backgroundTexture);
    // Scale the background to fit the window size
    float scaleX = static_cast<float>(window.getSize().x) / backgroundTexture.getSize().x;
    float scaleY = static_cast<float>(window.getSize().y) / backgroundTexture.getSize().y;

    backgroundSprite.setScale(scaleX, scaleY);
    // Used to position your window on every launch. Use according to your needs.
    window.setPosition(Vector2i(500, 200));

    // Initializing Background Music.
    Music bgMusic;
    if (!bgMusic.openFromFile("Music/risk.ogg")) {
        cout << "Error: Could not load music file!" << endl;
    }
    bgMusic.setVolume(30);
    bgMusic.setLoop(true);
    bgMusic.play();

    // Initializing Player and Player Sprites.
    float player_x = (gameRows / 2) * boxPixelsX;
    float player_y = (gameColumns - 4) * boxPixelsY;

    Texture playerTexture;
    Sprite playerSprite;
    playerTexture.loadFromFile("Textures/spray.png");
    playerSprite.setScale(1, 1);
    playerSprite.setTexture(playerTexture);

    // Initializing Bullet and Bullet Sprites
    float bullet_x = player_x;
    float bullet_y = player_y;
    bool bullet_exists = false;

    Clock bulletClock;
    Texture bulletTexture;
    Sprite bulletSprite;
    bulletTexture.loadFromFile("Textures/bullet.png");
    bulletSprite.setTexture(bulletTexture);
    bulletSprite.setScale(1, 1);
    bulletSprite.setTextureRect(sf::IntRect(0, 0, boxPixelsX, boxPixelsY));

    // The ground on which player moves
    RectangleShape groundRectangle(Vector2f(960, 64));
    groundRectangle.setPosition(0, (gameColumns - 2) * boxPixelsY);
    groundRectangle.setFillColor(Color::Yellow);
    // regular bee
    Texture regularbeeTexture;
    Sprite regularbeeSprite;
    regularbeeTexture.loadFromFile("Textures/Regular_bee.png");
    regularbeeSprite.setScale( 1, 1);
    regularbeeSprite.setTexture(regularbeeTexture);
    // honeycomb
    Texture honeycombTexture;
    Sprite honeycombSprite;
    honeycombTexture.loadFromFile("Textures/honeycomb.png");
    honeycombSprite.setScale( 1, 1);
    honeycombSprite.setTexture(honeycombTexture);
    
    Texture obstacleTexture;
    Sprite obstacleSpriteLeft;
    Sprite obstacleSpriteRight;
    obstacleTexture.loadFromFile("Textures/obstacles.png"); // Load the obstacle texture
    obstacleSpriteLeft.setTexture(obstacleTexture);
    obstacleSpriteRight.setTexture(obstacleTexture);
    obstacleSpriteRight.setScale(10, 10);
    obstacleSpriteLeft.setScale(10, 10);
    
    // loading hummingbird
    Texture hummingbirdTexture;
    Sprite hummingbirdSprite;
    hummingbirdTexture.loadFromFile("Textures/bird.png");  // Load hummingbird texture
    hummingbirdSprite.setTexture(hummingbirdTexture);
    hummingbirdSprite.setScale(2, 2);

    int countdown = 168;  // Starting countdown value
    // Display countdown in the upper right corner
    Font font1;
    if (!font1.loadFromFile("Font/OpenSans-ExtraBold.ttf")) {
        cout << "Error loading font!" << endl;
    }
    Text countdownText;
    countdownText.setFont(font1);
    // scoring system 
    Font font2;
    int score = 0;
    if (!font2.loadFromFile("Font/rushford.ttf")) {
        cout << "Error loading font!" << endl;
    }
    Text scoreText;
    scoreText.setFont(font2);
    // buzz bombers 
    Font font3;
    if (!font3.loadFromFile("Font/playful.ttf")) {
        cout << "Error loading font!" << endl;
    }
    Text gamenameText;
    gamenameText.setFont(font3);
        
    // Player lives tracking
    int playerLives = 3; // Player starts with 3 lives
    // Bee movement variables for 3 bees
    float bee_x[20]; // Increase size for more bees
    float bee_y[20];
    int beeDirection[20]; // 1 = right, -1 = left
    bool bee_alive[20] = { true, true, true }; // Increase size if needed
    bool firstBeeKilled = false;
    int totalBees = 20; // Modify this for subsequent levels if needed

    int numBees = 4; // Starting with 4 bees
// Randomizing the starting positions and directions of the bees
for (int i = 0; i < numBees; ++i) {
    bee_x[i] = rand() % (resolutionX - 32);  // Random X position
    bee_y[i] = 0.0f; // All bees start at the top of the screen
    beeDirection[i] = (rand() % 2 == 0) ? 1 : -1; // Random direction: 1 (right) or -1 (left)
    bee_alive[i] = true; // Mark bees as alive
}
    int beereachedbottom = 0; 
    float honeycomb_x[23];
    float honeycomb_y[23];
    int honeycombCount = 0;
    int totalBeesSpawned = 4; // Start with 4 bees
    bool isSpacePressed = true;
    int bulletCount = 0;
    
    // Hummingbird variables
    float hummingbird_x = -32; // Initially off-screen
    float hummingbird_y = -32;
    bool hummingbird_active = false; // Will become true once first bee is killed
    float hummingbird_speed = 7.0f;
    int hummingbirdHitCount = 0; // Track how many times the hummingbird has been hit
    Clock hummingbirdLeaveClock; // To track the time the hummingbird is off-screen
    bool hummingbirdOnCooldown = false; // Flag to indicate if hummingbird is in cooldown
    Clock delayClock;
    // Generate 3 pre-randomized honeycombs at random positions
    for (int i = 0; i < 3; ++i) {
        honeycomb_x[i] = rand() % (resolutionX - boxPixelsX); // Random X position
        honeycomb_y[i] = rand() % (resolutionY / 2); // Random Y position (placed higher up the screen)
        honeycombSprite.setPosition(honeycomb_x[i], honeycomb_y[i]);
            window.draw(honeycombSprite);
        honeycombCount = 3;} // Set the count of honeycombs to 3
    int totalSprays = 0;
    bool startGame = showMenu(window, backgroundSprite, font1, font2, font3);
    if (!startGame) {
        return 0; // Exit if the player chooses to quit
    }
    
while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed) {
                return 0;
            }
        }
        int levelChoice = showMenu(window, backgroundSprite, font1, font2, font3);

switch (levelChoice) {
    case 1:
        while (window.isOpen() && !areAllBeesKilled(bee_alive, totalBees)) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
        }
movePlayer(player_x, playerSprite); // Calling the movePlayer function to handle player movement.
        
        shootBullet(bullet_x, bullet_y, bullet_exists, isSpacePressed, player_x, player_y, bulletCount, countdown);

        
        if (bullet_exists == true) {
            moveBullet(bullet_y, bullet_exists, bulletClock);
            drawBullet(window, bullet_x, bullet_y, bulletSprite);
        } else {
            bullet_x = player_x;
            bullet_y = player_y;
        }
        // Check for bullet collisions with bees
for (int i = 0; i < numBees; ++i) {
    if (bee_alive[i] && checkBulletCollision(bullet_x, bullet_y, bee_x, bee_y, bee_alive, i, score)) {
    // If bee is killed, replace with honeycomb
    honeycomb_x[honeycombCount] = bee_x[i]+40;
    honeycomb_y[honeycombCount] = bee_y[i];
    honeycombCount++;

    // Spawn a new bee in place of the killed one
    spawnBees(bee_x, bee_y, beeDirection, numBees, firstBeeKilled, bee_alive, totalBeesSpawned);

    // Activate hummingbird when the first bee is killed
    if (!firstBeeKilled) {
        hummingbird_active = true;
        firstBeeKilled = true; // Make sure it's only activated once
        hummingbird_x = rand() % (resolutionX - 32); // Random starting position
        hummingbird_y = rand() % (resolutionY - 32); // Random starting position
    }
}
}
        // Move bees
moveBees(bee_x, bee_y, beeDirection, numBees, honeycomb_x, honeycomb_y, honeycombCount, beereachedbottom);
// humming bird functionalities
// Check if the bullet hits the hummingbird
     if (hummingbird_active) {
    moveHummingbird(hummingbird_x, hummingbird_y, hummingbird_speed);
    checkHummingbirdCollisionWithHoneycomb(hummingbird_x, hummingbird_y, honeycomb_x, honeycomb_y, honeycombCount, score);
}
if (hummingbird_active){
    hummingbirdSprite.setPosition(hummingbird_x, hummingbird_y);
    window.draw(hummingbirdSprite);
}
         // Draw bees that are still alive
        for (int i = 0; i < numBees; ++i) {
            if (bee_alive[i]) {
                regularbeeSprite.setPosition(bee_x[i], bee_y[i]);
                window.draw(regularbeeSprite);
            }
        }
        // Draw honeycombs in place of killed bees
       for (int i = 0; i < honeycombCount; ++i) {
            honeycombSprite.setPosition(honeycomb_x[i], honeycomb_y[i]);
            window.draw(honeycombSprite);
        }
        for (int i = 0; i < honeycombCount; ++i) {
        // Ensure honeycomb is initialized
        if (honeycomb_x[i] != 0 && honeycomb_y[i] != 0) {
            if (bullet_x >= honeycomb_x[i] && bullet_x <= honeycomb_x[i] + boxPixelsX &&
                bullet_y >= honeycomb_y[i] && bullet_y <= honeycomb_y[i] + boxPixelsY) {
                
                // Honeycomb removed
                for (int j = i; j < honeycombCount - 1; ++j) {
                    honeycomb_x[j] = honeycomb_x[j + 1];
                    honeycomb_y[j] = honeycomb_y[j + 1];
                }
                --honeycombCount; // Decrease honeycomb count// Decrease the honeycomb count
            }
        }
        }
        if (areAllBeesKilled(bee_alive, totalBees)) {
        // Mark Level 1 as complete
        displayLevelCompleted(window, font3, backgroundSprite, delayClock);

        // Clear honeycombs and hummingbird
        for (int i = 0; i < honeycombCount; ++i) {
            honeycomb_x[i] = -1; // Move off-screen
            honeycomb_y[i] = -1; // Move off-screen
        }
        honeycombCount = 0;

        hummingbird_active = false; // Hide the hummingbird
        hummingbird_x = -1; // Move hummingbird off-screen
        hummingbird_y = -1; // Move hummingbird off-screen

        // Transition logic (if needed, e.g., move to Level 2)
        // ...
        }
        // green border
        window.draw(groundRectangle);
        // buzzbombers
        gamenameText.setString("BUZZ BOMBERS");
        gamenameText.setCharacterSize(70);
        gamenameText.setFillColor(Color::Black);
        gamenameText.setPosition(resolutionX - 650,resolutionY - 75);  // Position at upper-right
        window.draw(gamenameText);
        // score 
        scoreText.setString("Score: " + to_string(score));  // Display the score
        scoreText.setPosition(resolutionX -180, resolutionY - 60);// Position the score text near the bottom-right corner of the screen
        scoreText.setCharacterSize(40);
        scoreText.setFillColor(Color::White);
        window.draw(scoreText);  // Draw the score
        // Draw the remaining lives (spray cans) based on playerLives
        drawLives(window, playerLives, playerSprite, countdown);
        // drawing the player spraycan
        drawPlayer(window, player_x, player_y, playerSprite);

        // drawing the count down text for bullets
        countdownText.setString("bullets:" + to_string(countdown));
        countdownText.setCharacterSize(20);
        countdownText.setFillColor(Color::Yellow);
        countdownText.setPosition(resolutionX - 120, 10);  // Position at upper-right
        window.draw(countdownText);
        /////////////////////////////////
        
        window.display();
        window.clear();
    }
  // Start Level 1
        break;
    case 2:
          // Start Level 2
        break;
    case 3:
        // Start Level 3
        break;
    default:
        window.close();  // Exit the game
        break;
}

	
    }
    
}
 ///////////////////////////////////////////////////////////////////////////
//                                                                        //  
// Write your functions definitions here. Some have been written for you. //
//                                                                        //  
////////////////////////////////////////////////////////////////////////////
void drawPlayer(RenderWindow& window, float& player_x, float& player_y, Sprite& playerSprite) {
    playerSprite.setPosition(player_x, player_y);
    window.draw(playerSprite);
}

void moveBullet(float& bullet_y, bool& bullet_exists, Clock& bulletClock) {
    // Update bullet position only after a short delay for proper movement
    if (bulletClock.getElapsedTime().asMilliseconds() < 20)
        return;

    bulletClock.restart();
    bullet_y -= 13;  // Move the bullet upward

    // If the bullet has moved off the screen (reached the top), make it inactive
    if (bullet_y < -32) {
        bullet_exists = false;  // Bullet is no longer active
    }
}


void drawBullet(sf::RenderWindow& window, float& bullet_x, float& bullet_y, Sprite& bulletSprite) {
    bulletSprite.setPosition(bullet_x, bullet_y);
    window.draw(bulletSprite);
}

// Function to handle player movement, restricts left and right movement
void movePlayer(float& player_x, Sprite& playerSprite) {
    const float moveSpeed = 1.5f;
        if (Keyboard::isKeyPressed(Keyboard::Left) && player_x > 0) {
            player_x -= moveSpeed;
        }
        if (Keyboard::isKeyPressed(Keyboard::Right) && player_x < resolutionX - playerSprite.getGlobalBounds().width) {
            player_x += moveSpeed;
        }
}
// shooting the bulet
void shootBullet(float& bullet_x, float& bullet_y, bool& bullet_exists, bool& isSpacePressed, float player_x, float player_y, int& bulletCount, int& countdown) {
    // Only shoot a bullet if there is no active bullet (bullet_exists == false) and there is space left in the countdown
    if (bullet_exists == false && Keyboard::isKeyPressed(Keyboard::Space) && !isSpacePressed && bulletCount < 168) {
        bullet_x = player_x + (boxPixelsX / 2) - 8;  // Center the bullet with respect to the player
        bullet_y = player_y;
        bullet_exists = true;  // Mark the bullet as active
        isSpacePressed = true;  // Prevent continuous firing by marking space as pressed
        bulletCount++;  // Increment the bullet count
        --countdown;  // Decrement the countdown (i.e., number of bullets left)
    }
    
    // Reset spacebar after it is released to allow shooting again
    if (!Keyboard::isKeyPressed(Keyboard::Space)) {
        isSpacePressed = false;
    }
}


// fucntion for movement and restriction and collision of bee
void moveBees(float bee_x[], float bee_y[], int beeDirection[], int numBees, float honeycomb_x[], float honeycomb_y[], int honeycombCount,int& beereachedbottom) {
    const float beeSpeed = 0.5f;
    const float verticalMove = 15.0f;
    const float screenWidth = resolutionX;
    const float screenHeight = resolutionY;

    for (int i = 0; i < numBees; ++i) {
        // Move the bee horizontally based on direction
        bee_x[i] += beeSpeed * beeDirection[i];

        // Check if the bee collides with the edge of the screen
        if (bee_x[i] >= screenWidth - 32 || bee_x[i] <= 0) {
            beeDirection[i] *= -1; // Reverse direction
            bee_y[i] += verticalMove*2; // Move down after hitting the screen edge
        }
        // Check if the bee collides with any honeycomb
        for (int j = 0; j < honeycombCount; ++j) {
            if (honeycomb_x[j] != 0 && honeycomb_y[j] != 0 && // Ensure honeycomb is initialized
                bee_x[i] >= honeycomb_x[j] && bee_x[i] <= honeycomb_x[j] + 1.5*boxPixelsX &&
                bee_y[i] >= honeycomb_y[j] && bee_y[i] <= honeycomb_y[j] + 1.5*boxPixelsY) {
                
                // Collision detected with honeycomb, reverse direction and move down
                beeDirection[i] *= -1; // Reverse the direction
                bee_y[i] += verticalMove*2; // Move the bee down after collision with honeycomb
                break; // Continue checking the next honeycomb
            }
        }
    }
}
// Modify the checkBulletCollision function to ensure only bees get hit by bullets
bool checkBulletCollision(float bullet_x, float bullet_y, float bee_x[], float bee_y[], bool bee_alive[], int beeIndex, int& score) {
    if (bullet_x >= bee_x[beeIndex] && bullet_x <= bee_x[beeIndex] + boxPixelsX &&
        bullet_y >= bee_y[beeIndex] && bullet_y <= bee_y[beeIndex] + boxPixelsY) {
        bee_alive[beeIndex] = false;  // Mark bee as dead
        score += 100;  // Increase score by 100
        return true;  // Bullet hit the bee
    }
    return false;  // No collision
}
void spawnBees(float bee_x[], float bee_y[], int beeDirection[], int& numBees, bool& firstBeeKilled, bool (&bee_alive)[20], int& totalBeesSpawned) {
    for (int i = 0; i < numBees; ++i) {
        if (!bee_alive[i] && totalBeesSpawned < 20) { // Only spawn a new bee if the counter is less than 20
            // Spawn a new bee at a random X position at the top of the screen
            bee_x[i] = rand() % (resolutionX - 32);  // Random X position
            bee_y[i] = 0.0f; // Place it at the top of the screen
            beeDirection[i] = (rand() % 2 == 0) ? 1 : -1; // Random direction: 1 (right) or -1 (left)
            bee_alive[i] = true; // Mark the new bee as alive

            totalBeesSpawned++; // Increment the bee spawn counter
            break; // Only replace one dead bee at a time
        }
    }
}
// function to draw lives
void drawLives(RenderWindow& window, int playerLives, Sprite& playerSprite, int countdown) {
if (countdown >= 113 && countdown <=168){
    for (int i = 0; i < playerLives; i++) {
        playerSprite.setPosition(10 + i * (32 + 10), resolutionY - 60);
        window.draw(playerSprite);
    }
}
else if (countdown >= 57 && countdown <=112){
    for (int i = 0; i < playerLives-1; i++) {
        playerSprite.setPosition(10 + i * (32 + 10), resolutionY - 60);
        window.draw(playerSprite);
    }
}
else if (countdown >= 1 && countdown <=56){
    for (int i = 0; i < playerLives-2; i++) {
        playerSprite.setPosition(10 + i * (32 + 10), resolutionY - 60);
        window.draw(playerSprite);
    }
}
else if(countdown == 0){
    for (int i = 0; i < playerLives-3; i++) {
        playerSprite.setPosition(10 + i * (32 + 10), resolutionY - 60);
        window.draw(playerSprite);
    }
}
}
void moveHummingbird(float& hummingbird_x, float& hummingbird_y, float hummingbird_speed) {
        // Original hummingbird movement code
        static int direction = rand() % 8; // Random initial direction (0-7)
        static Clock pauseClock;
        static Clock moveClock;

        if (pauseClock.getElapsedTime().asSeconds() > 1.0f) {
            direction = rand() % 8; // Randomly choose a new direction (0-7)
            pauseClock.restart();
        }

        if (moveClock.getElapsedTime().asMilliseconds() > 20) { // Control speed
            moveClock.restart();
            switch (direction) {
                case 0: // Move up
                    if (hummingbird_y > 0)
                        hummingbird_y -= hummingbird_speed;
                    break;
                case 1: // Move right
                    if (hummingbird_x < resolutionX - boxPixelsX)
                        hummingbird_x += hummingbird_speed;
                    break;
                case 2: // Move down
                    if (hummingbird_y < resolutionY - 85 - boxPixelsY)
                        hummingbird_y += hummingbird_speed;
                    break;
                case 3: // Move left
                    if (hummingbird_x > 0)
                        hummingbird_x -= hummingbird_speed;
                    break;
                case 4: // Move up-right
                    if (hummingbird_y > 0 && hummingbird_x < resolutionX - boxPixelsX) {
                        hummingbird_y -= hummingbird_speed;
                        hummingbird_x += hummingbird_speed;
                    }
                    break;
                case 5: // Move down-right
                    if (hummingbird_y < resolutionY - 85 - boxPixelsY && hummingbird_x < resolutionX - boxPixelsX) {
                        hummingbird_y += hummingbird_speed;
                        hummingbird_x += hummingbird_speed;
                    }
                    break;
                case 6: // Move down-left
                    if (hummingbird_y < resolutionY - 85 - boxPixelsY && hummingbird_x > 0) {
                        hummingbird_y += hummingbird_speed;
                        hummingbird_x -= hummingbird_speed;
                    }
                    break;
                case 7: // Move up-left
                    if (hummingbird_y > 0 && hummingbird_x > 0) {
                        hummingbird_y -= hummingbird_speed;
                        hummingbird_x -= hummingbird_speed;
                    }
                    break;
            }
        }
    }

// humming bird and honeycomb interaction
void checkHummingbirdCollisionWithHoneycomb(float hummingbird_x, float hummingbird_y, float honeycomb_x[], float honeycomb_y[], int& honeycombCount, int& score) {
    for (int i = 0; i < honeycombCount; ++i) {
        if (honeycomb_x[i] != -1 && honeycomb_y[i] != -1 && hummingbird_x >= honeycomb_x[i] && hummingbird_x <= honeycomb_x[i] + 2*boxPixelsX && hummingbird_y >= honeycomb_y[i] && hummingbird_y <= honeycomb_y[i] + 2*boxPixelsY) {
            // Honeycomb removed
                for (int j = i; j < honeycombCount - 1; ++j) {
                    honeycomb_x[j] = honeycomb_x[j + 1];
                    honeycomb_y[j] = honeycomb_y[j + 1];
                }
                --honeycombCount; // Decrease honeycomb count// Decrease the honeycomb count
                // score granted accoring to honeycomb position
            if (honeycomb_y[i] < resolutionY / 24) {
                    score += 1000;} // Top two tiers
            else if (honeycomb_y[i] < resolutionY * 2 / 24) {
                    score += 800;} // 3rd, 4th, and 5th tiers
            else {
                    score += 500;} // Bottom tiers
            break;
        }
    }
}
// Function to show the menu screen
bool showMenu(RenderWindow& window, Sprite& backgroundSprite, Font& font1, Font& font2, Font& font3) {
    Text title("Buzz Bombers", font3, 70);
    title.setFillColor(Color::Yellow);
    title.setStyle(Text::Bold);
    title.setPosition(window.getSize().x / 2 - title.getLocalBounds().width / 2, 100);

    // Menu Options
    Text level1Option("Press 1 for Level 1", font2, 40);
    level1Option.setFillColor(Color::White);
    level1Option.setPosition(window.getSize().x / 2 - level1Option.getLocalBounds().width / 2, 200);

    Text level2Option("Press 2 for Level 2", font2, 40);
    level2Option.setFillColor(Color::White);
    level2Option.setPosition(window.getSize().x / 2 - level2Option.getLocalBounds().width / 2, 300);

    Text level3Option("Press 3 for Level 3", font2, 40);
    level3Option.setFillColor(Color::White);
    level3Option.setPosition(window.getSize().x / 2 - level3Option.getLocalBounds().width / 2, 400);

    Text exitOption("Press 0 to Exit", font2, 40);
    exitOption.setFillColor(Color::White);
    exitOption.setPosition(window.getSize().x / 2 - exitOption.getLocalBounds().width / 2, 500);

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
            if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::Num1) {
                    return 1; // Start Level 1
                }
                if (event.key.code == Keyboard::Num2) {
                    return 2; // Start Level 2
                }
                if (event.key.code == Keyboard::Num3) {
                    return 3; // Start Level 3
                }
                if (event.key.code == Keyboard::Num0) {
                    return 0; // Exit the game
                }
            }
        }

        // Clear the window and draw the menu
        window.clear();
        window.draw(backgroundSprite);
        window.draw(title);
        window.draw(level1Option);
        window.draw(level2Option);
        window.draw(level3Option);
        window.draw(exitOption);
        window.display();
    }
    return 0; // Default exit if the window is closed
}

bool checkBulletCollisionWithHummingbird(float bullet_x, float bullet_y, float hummingbird_x, float hummingbird_y, bool& hummingbird_active, int& hummingbirdHitCount, bool& hummingbirdOnCooldown,Clock& hummingbirdLeaveClock) {
    if (bullet_x >= hummingbird_x && bullet_x <= hummingbird_x + boxPixelsX &&
        bullet_y >= hummingbird_y && bullet_y <= hummingbird_y + boxPixelsY) {
        
        // Increase the hit count
        hummingbirdHitCount++;

        if (hummingbirdHitCount == 3) {
            // If hummingbird has been hit 3 times, make it leave the screen for 10 seconds
            hummingbirdOnCooldown = true;
            hummingbird_active = false; // Hide the hummingbird
            hummingbirdLeaveClock.restart(); // Start the cooldown timer
        }
        
        return true; // Bullet hit the hummingbird
    }
    return false; // No collision
}
void displayLevelCompleted(RenderWindow& window, Font& font, Sprite& backgroundSprite, Clock& delayClock) {
    Text levelCompleted("Level 1 Completed!", font, 50);
    levelCompleted.setFillColor(Color::Yellow);
    levelCompleted.setStyle(Text::Bold);
    levelCompleted.setPosition(window.getSize().x / 2 - levelCompleted.getLocalBounds().width / 2, window.getSize().y / 2 - levelCompleted.getLocalBounds().height / 2);

    // Display the message for 3 seconds
    while (delayClock.getElapsedTime().asSeconds() < 3.0f) {
        window.clear();
        window.draw(backgroundSprite);
        window.draw(levelCompleted);
        window.display();
    }
    delayClock.restart();
}
bool areAllBeesKilled(bool bee_alive[], int totalBees) {
    for (int i = 0; i < totalBees; ++i) {
        if (bee_alive[i]) {
            return false; // If any bee is alive, return false
        }
    }
    return true; // All bees are killed
}

