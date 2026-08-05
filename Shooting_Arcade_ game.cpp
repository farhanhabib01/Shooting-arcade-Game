//#include <SFML/Graphics.hpp>
//#include <SFML/Audio.hpp>
//#include <vector>
//#include <cstdlib>
//#include <ctime>
//#include <sstream>
//#include <cmath>
//#include <string>
//
//// ============================================================
////  COMPILE COMMAND (Linux/macOS):
////  g++ shooting_game.cpp -o shooting_game -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
////  COMPILE COMMAND (Windows with MinGW):
////  g++ shooting_game.cpp -o shooting_game -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
////
////  NO EXTERNAL PNGs REQUIRED — everything is drawn with SFML shapes.
//// ============================================================
//
//// ---- Constants ----
//const int WIN_W = 900;
//const int WIN_H = 600;
//const float KILLER_SPAWN_TIME = 2.0f;   // seconds between spawns
//const float BULLET_SPEED = 600.f;
//const int   MAX_HEALTH = 3;
//
//// ---- Colour palette ----
//const sf::Color BG_TOP(20, 20, 40);
//const sf::Color BG_BOT(10, 10, 20);
//const sf::Color KILLER_CLR(200, 50, 50);
//const sf::Color HEAD_CLR(240, 180, 130);
//const sf::Color PANEL_CLR(30, 30, 60, 220);
//const sf::Color BULLET_CLR(255, 230, 0);
//const sf::Color HIT_CLR(255, 80, 0);
//
//// ================================================================
////  Simple structs
//// ================================================================
//struct Killer {
//    sf::Vector2f pos;
//    float speed;
//    bool  alive;
//    float hitFlash; // seconds remaining of hit flash
//
//    // Simple animated body parts
//    float walkAnim; // radians for leg swing
//};
//
//struct Bullet {
//    sf::Vector2f pos;
//    sf::Vector2f vel;
//    bool alive;
//};
//
//struct Particle {
//    sf::Vector2f pos, vel;
//    float life, maxLife;
//    sf::Color color;
//};
//
//// ================================================================
////  Drawing helpers (no textures needed)
//// ================================================================
//void drawKiller(sf::RenderWindow& win, const Killer& k) {
//    float x = k.pos.x, y = k.pos.y;
//    sf::Color body = k.hitFlash > 0.f ? HIT_CLR : KILLER_CLR;
//    sf::Color head = k.hitFlash > 0.f ? sf::Color::White : HEAD_CLR;
//
//    // Legs
//    float legSwing = std::sin(k.walkAnim) * 15.f;
//    sf::RectangleShape leg(sf::Vector2f(8, 22));
//    leg.setFillColor(sf::Color(120, 30, 30));
//    leg.setOrigin(4, 0);
//    leg.setPosition(x - 8, y + 26);
//    leg.setRotation(legSwing);
//    win.draw(leg);
//    leg.setPosition(x + 8, y + 26);
//    leg.setRotation(-legSwing);
//    win.draw(leg);
//
//    // Body
//    sf::RectangleShape torso(sf::Vector2f(28, 30));
//    torso.setFillColor(body);
//    torso.setOrigin(14, 0);
//    torso.setPosition(x, y);
//    win.draw(torso);
//
//    // Arms
//    sf::RectangleShape arm(sf::Vector2f(8, 20));
//    arm.setFillColor(body);
//    arm.setOrigin(4, 0);
//    arm.setPosition(x - 18, y + 4);
//    arm.setRotation(-legSwing * 0.5f);
//    win.draw(arm);
//    arm.setPosition(x + 18, y + 4);
//    arm.setRotation(legSwing * 0.5f);
//    win.draw(arm);
//
//    // Head
//    sf::CircleShape headCirc(14);
//    headCirc.setFillColor(head);
//    headCirc.setOrigin(14, 14);
//    headCirc.setPosition(x, y - 10);
//    win.draw(headCirc);
//
//    // Eyes
//    sf::CircleShape eye(3);
//    eye.setFillColor(sf::Color::Red);
//    eye.setOrigin(3, 3);
//    eye.setPosition(x - 5, y - 13);
//    win.draw(eye);
//    eye.setPosition(x + 5, y - 13);
//    win.draw(eye);
//
//    // Weapon (gun shape)
//    sf::RectangleShape gun(sf::Vector2f(18, 5));
//    gun.setFillColor(sf::Color(60, 60, 60));
//    gun.setOrigin(0, 2);
//    gun.setPosition(x + 18, y + 8);
//    win.draw(gun);
//}
//
//void drawBackground(sf::RenderWindow& win) {
//    // Gradient sky
//    sf::VertexArray bg(sf::Quads, 4);
//    bg[0] = sf::Vertex(sf::Vector2f(0, 0), BG_TOP);
//    bg[1] = sf::Vertex(sf::Vector2f(WIN_W, 0), BG_TOP);
//    bg[2] = sf::Vertex(sf::Vector2f(WIN_W, WIN_H), BG_BOT);
//    bg[3] = sf::Vertex(sf::Vector2f(0, WIN_H), BG_BOT);
//    win.draw(bg);
//
//    // Ground
//    sf::RectangleShape ground(sf::Vector2f(WIN_W, 80));
//    ground.setFillColor(sf::Color(40, 80, 40));
//    ground.setPosition(0, WIN_H - 80);
//    win.draw(ground);
//
//    // Some buildings in background
//    sf::Color bldg(25, 25, 55);
//    for (int i = 0; i < 6; i++) {
//        sf::RectangleShape b(sf::Vector2f(80, 100 + i * 20));
//        b.setFillColor(bldg);
//        b.setPosition(60 + i * 140, WIN_H - 80 - (100 + i * 20));
//        win.draw(b);
//        // Windows
//        sf::RectangleShape wnd(sf::Vector2f(12, 12));
//        wnd.setFillColor(sf::Color(255, 240, 100, 150));
//        for (int r = 0; r < 3; r++)
//            for (int c = 0; c < 3; c++) {
//                wnd.setPosition(b.getPosition().x + 10 + c * 22, b.getPosition().y + 10 + r * 22);
//                win.draw(wnd);
//            }
//    }
//}
//
//void drawCrosshair(sf::RenderWindow& win, sf::Vector2f pos) {
//    float r = 18.f, th = 2.f;
//    sf::RectangleShape h(sf::Vector2f(r * 2, th));
//    h.setFillColor(sf::Color(0, 255, 0, 200));
//    h.setOrigin(r, th / 2);
//    h.setPosition(pos);
//    win.draw(h);
//    sf::RectangleShape v(sf::Vector2f(th, r * 2));
//    v.setFillColor(sf::Color(0, 255, 0, 200));
//    v.setOrigin(th / 2, r);
//    v.setPosition(pos);
//    win.draw(v);
//    sf::CircleShape c(r);
//    c.setFillColor(sf::Color::Transparent);
//    c.setOutlineColor(sf::Color(0, 255, 0, 180));
//    c.setOutlineThickness(th);
//    c.setOrigin(r, r);
//    c.setPosition(pos);
//    win.draw(c);
//}
//
//// ================================================================
////  Main
//// ================================================================
//int main() {
//    std::srand((unsigned)std::time(nullptr));
//
//    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), "Killer Shooter", sf::Style::Close);
//    window.setFramerateLimit(60);
//    window.setMouseCursorVisible(false);
//
//    sf::Font font;
//    // Try to load a system font; fall back gracefully
//    bool fontLoaded = font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf");
//    if (!fontLoaded) fontLoaded = font.loadFromFile("C:/Windows/Fonts/arial.ttf");
//    if (!fontLoaded) fontLoaded = font.loadFromFile("/System/Library/Fonts/Helvetica.ttc");
//
//    // ---- Game state ----
//    enum GameState { MENU, PLAYING, GAMEOVER };
//    GameState state = MENU;
//
//    std::vector<Killer>   killers;
//    std::vector<Bullet>   bullets;
//    std::vector<Particle> particles;
//
//    int   score = 0;
//    int   health = MAX_HEALTH;
//    float spawnTimer = 0.f;
//    float spawnDelay = KILLER_SPAWN_TIME;
//    int   wave = 1;
//    int   killsInWave = 0;
//
//    sf::Clock clock;
//
//    // Target selector: which row are killers on (3 lanes)
//    const float LANES[3] = { WIN_H - 80 - 60,  WIN_H - 80 - 100, WIN_H - 80 - 140 };
//    int selectedLane = 1; // default middle
//
//    // ---- UI panel rects ----
//    // Bottom panel
//    sf::RectangleShape panel(sf::Vector2f(WIN_W, 80));
//    panel.setFillColor(PANEL_CLR);
//    panel.setPosition(0, WIN_H - 80);
//
//    // Lane buttons
//    sf::RectangleShape laneBtn[3];
//    const char* laneLabel[3] = { "Top Lane","Mid Lane","Bot Lane" };
//    for (int i = 0; i < 3; i++) {
//        laneBtn[i].setSize(sf::Vector2f(110, 36));
//        laneBtn[i].setOutlineThickness(2);
//        laneBtn[i].setPosition(10 + i * 120, WIN_H - 70);
//    }
//
//    // SHOOT button
//    sf::RectangleShape shootBtn(sf::Vector2f(120, 50));
//    shootBtn.setFillColor(sf::Color(180, 30, 30));
//    shootBtn.setOutlineColor(sf::Color::White);
//    shootBtn.setOutlineThickness(2);
//    shootBtn.setPosition(WIN_W - 140, WIN_H - 70);
//
//    // ========================
//    auto spawnKiller = [&]() {
//        Killer k;
//        k.pos = { (float)WIN_W + 30.f, LANES[std::rand() % 3] };
//        k.speed = 60.f + std::rand() % (int)(30 + wave * 10);
//        k.alive = true;
//        k.hitFlash = 0.f;
//        k.walkAnim = 0.f;
//        killers.push_back(k);
//        };
//
//    auto spawnParticles = [&](sf::Vector2f pos, sf::Color col) {
//        for (int i = 0; i < 12; i++) {
//            Particle p;
//            p.pos = pos;
//            float angle = (std::rand() % 360) * 3.14159f / 180.f;
//            float speed = 40.f + std::rand() % 120;
//            p.vel = { std::cos(angle) * speed, std::sin(angle) * speed };
//            p.life = p.maxLife = 0.4f + (std::rand() % 40) / 100.f;
//            p.color = col;
//            particles.push_back(p);
//        }
//        };
//
//    auto fireShot = [&]() {
//        // Shoot from left side toward the selected lane
//        Bullet b;
//        b.pos = { 50.f, LANES[selectedLane] };
//        b.vel = { BULLET_SPEED, 0.f };
//        b.alive = true;
//        bullets.push_back(b);
//        };
//
//    auto resetGame = [&]() {
//        killers.clear(); bullets.clear(); particles.clear();
//        score = 0; health = MAX_HEALTH; wave = 1; killsInWave = 0;
//        spawnTimer = 0.f; spawnDelay = KILLER_SPAWN_TIME;
//        selectedLane = 1;
//        };
//
//    // ========================  GAME LOOP  ========================
//    while (window.isOpen()) {
//        float dt = clock.restart().asSeconds();
//        if (dt > 0.1f) dt = 0.1f;
//
//        sf::Vector2f mouse = (sf::Vector2f)sf::Mouse::getPosition(window);
//
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed) window.close();
//
//            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
//                window.close();
//
//            if (state == MENU) {
//                if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed)
//                {
//                    resetGame(); state = PLAYING;
//                }
//            }
//            else if (state == GAMEOVER) {
//                if (event.type == sf::Event::KeyPressed || event.type == sf::Event::MouseButtonPressed)
//                {
//                    state = MENU;
//                }
//            }
//            else if (state == PLAYING) {
//                if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
//                    // Check lane buttons
//                    for (int i = 0; i < 3; i++) {
//                        if (laneBtn[i].getGlobalBounds().contains(mouse)) {
//                            selectedLane = i;
//                        }
//                    }
//                    // Check shoot button
//                    if (shootBtn.getGlobalBounds().contains(mouse)) {
//                        fireShot();
//                    }
//                }
//                // Space or Enter to shoot
//                if (event.type == sf::Event::KeyPressed) {
//                    if (event.key.code == sf::Keyboard::Space || event.key.code == sf::Keyboard::Return)
//                        fireShot();
//                    if (event.key.code == sf::Keyboard::Up)   selectedLane = 0;
//                    if (event.key.code == sf::Keyboard::Down) selectedLane = 2;
//                    if (event.key.code == sf::Keyboard::Num1) selectedLane = 0;
//                    if (event.key.code == sf::Keyboard::Num2) selectedLane = 1;
//                    if (event.key.code == sf::Keyboard::Num3) selectedLane = 2;
//                }
//            }
//        }
//
//        // ---- Update ----
//        if (state == PLAYING) {
//            // Spawn
//            spawnTimer += dt;
//            if (spawnTimer >= spawnDelay) {
//                spawnTimer = 0.f;
//                spawnKiller();
//                // Maybe spawn multiple per wave
//                if (wave > 3 && std::rand() % 2 == 0) spawnKiller();
//            }
//
//            // Move killers
//            for (auto& k : killers) {
//                if (!k.alive) continue;
//                k.pos.x -= k.speed * dt;
//                k.walkAnim += dt * 5.f;
//                k.hitFlash = std::max(0.f, k.hitFlash - dt);
//
//                // Killer reaches player side
//                if (k.pos.x < 60.f) {
//                    k.alive = false;
//                    spawnParticles(k.pos, sf::Color(200, 50, 50));
//                    health--;
//                    if (health <= 0) { state = GAMEOVER; }
//                }
//            }
//
//            // Move bullets
//            for (auto& b : bullets) {
//                if (!b.alive) continue;
//                b.pos += b.vel * dt;
//                if (b.pos.x > WIN_W + 10) b.alive = false;
//
//                // Hit killers on same lane
//                for (auto& k : killers) {
//                    if (!k.alive) continue;
//                    // Same Y roughly
//                    if (std::abs(b.pos.y - k.pos.y) < 40.f &&
//                        std::abs(b.pos.x - k.pos.x) < 20.f) {
//                        b.alive = false;
//                        k.alive = false;
//                        spawnParticles(k.pos, sf::Color(255, 80, 0));
//                        score += 10 * wave;
//                        killsInWave++;
//                        if (killsInWave >= 10) {
//                            wave++;
//                            killsInWave = 0;
//                            spawnDelay = std::max(0.5f, KILLER_SPAWN_TIME - wave * 0.2f);
//                        }
//                    }
//                }
//            }
//
//            // Update particles
//            for (auto& p : particles) {
//                p.pos += p.vel * dt;
//                p.vel *= 0.9f;
//                p.life -= dt;
//            }
//            // Cleanup
//            killers.erase(std::remove_if(killers.begin(), killers.end(), [](auto& k) { return !k.alive; }), killers.end());
//            bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](auto& b) { return !b.alive; }), bullets.end());
//            particles.erase(std::remove_if(particles.begin(), particles.end(), [](auto& p) { return p.life <= 0; }), particles.end());
//        }
//
//        // ---- Draw ----
//        window.clear(BG_TOP);
//        drawBackground(window);
//
//        if (state == MENU) {
//            sf::RectangleShape overlay(sf::Vector2f(WIN_W, WIN_H));
//            overlay.setFillColor(sf::Color(0, 0, 0, 160));
//            window.draw(overlay);
//
//            if (fontLoaded) {
//                sf::Text title("KILLER SHOOTER", font, 56);
//                title.setFillColor(sf::Color(255, 80, 80));
//                title.setOutlineColor(sf::Color::Black);
//                title.setOutlineThickness(3);
//                title.setPosition(WIN_W / 2.f - title.getLocalBounds().width / 2.f, 160);
//                window.draw(title);
//
//                sf::Text sub("Press any key or click to Start", font, 26);
//                sub.setFillColor(sf::Color::White);
//                sub.setPosition(WIN_W / 2.f - sub.getLocalBounds().width / 2.f, 260);
//                window.draw(sub);
//
//                sf::Text ctrl("Controls:\n[1/2/3] or [Up/Down] = Select Lane\n[Space/Enter] or [SHOOT Button] = Fire\nKillers reaching your base cost health!", font, 18);
//                ctrl.setFillColor(sf::Color(200, 230, 200));
//                ctrl.setPosition(WIN_W / 2.f - 220, 340);
//                window.draw(ctrl);
//            }
//        }
//        else if (state == PLAYING || state == GAMEOVER) {
//            // Particles
//            for (auto& p : particles) {
//                float alpha = p.life / p.maxLife;
//                sf::CircleShape dot(4.f * alpha);
//                dot.setOrigin(4.f * alpha, 4.f * alpha);
//                dot.setFillColor(sf::Color(p.color.r, p.color.g, p.color.b, (sf::Uint8)(255 * alpha)));
//                dot.setPosition(p.pos);
//                window.draw(dot);
//            }
//
//            // Killers
//            for (auto& k : killers) drawKiller(window, k);
//
//            // Bullets
//            for (auto& b : bullets) {
//                sf::CircleShape dot(5);
//                dot.setFillColor(BULLET_CLR);
//                dot.setOrigin(5, 5);
//                dot.setPosition(b.pos);
//                window.draw(dot);
//                // Trail
//                sf::RectangleShape trail(sf::Vector2f(20, 3));
//                trail.setFillColor(sf::Color(255, 200, 0, 120));
//                trail.setOrigin(20, 1);
//                trail.setPosition(b.pos);
//                window.draw(trail);
//            }
//
//            // ---- HUD panel ----
//            window.draw(panel);
//
//            // Lane buttons
//            for (int i = 0; i < 3; i++) {
//                laneBtn[i].setFillColor(i == selectedLane ? sf::Color(60, 140, 60) : sf::Color(40, 40, 80));
//                laneBtn[i].setOutlineColor(i == selectedLane ? sf::Color::Green : sf::Color(100, 100, 150));
//                window.draw(laneBtn[i]);
//                if (fontLoaded) {
//                    sf::Text lt(laneLabel[i], font, 14);
//                    lt.setFillColor(sf::Color::White);
//                    lt.setPosition(laneBtn[i].getPosition().x + 6, laneBtn[i].getPosition().y + 8);
//                    window.draw(lt);
//                }
//            }
//
//            // SHOOT button
//            window.draw(shootBtn);
//            if (fontLoaded) {
//                sf::Text st("SHOOT!", font, 22);
//                st.setFillColor(sf::Color::White);
//                st.setPosition(shootBtn.getPosition().x + 10, shootBtn.getPosition().y + 10);
//                window.draw(st);
//            }
//
//            // Health hearts
//            for (int i = 0; i < MAX_HEALTH; i++) {
//                sf::CircleShape heart(12);
//                heart.setFillColor(i < health ? sf::Color(220, 40, 40) : sf::Color(60, 60, 60));
//                heart.setOutlineColor(sf::Color::White);
//                heart.setOutlineThickness(1);
//                heart.setPosition(410 + i * 34, WIN_H - 65);
//                window.draw(heart);
//            }
//
//            // Score & Wave
//            if (fontLoaded) {
//                std::ostringstream ss;
//                ss << "Score: " << score;
//                sf::Text sc(ss.str(), font, 20);
//                sc.setFillColor(sf::Color::Yellow);
//                sc.setPosition(10, 10);
//                window.draw(sc);
//
//                std::ostringstream ws;
//                ws << "Wave: " << wave;
//                sf::Text wv(ws.str(), font, 20);
//                wv.setFillColor(sf::Color::Cyan);
//                wv.setPosition(WIN_W - 130, 10);
//                window.draw(wv);
//
//                // Selected lane indicator on field
//                sf::Text laneInd(">>> TARGET: " + std::string(laneLabel[selectedLane]) + " <<<", font, 18);
//                laneInd.setFillColor(sf::Color(100, 255, 100));
//                laneInd.setPosition(WIN_W / 2.f - laneInd.getLocalBounds().width / 2.f, 10);
//                window.draw(laneInd);
//            }
//
//            // Lane lines on field
//            for (int i = 0; i < 3; i++) {
//                sf::RectangleShape ll(sf::Vector2f(WIN_W - 80, 1));
//                ll.setFillColor(i == selectedLane ? sf::Color(0, 200, 0, 120) : sf::Color(255, 255, 255, 30));
//                ll.setPosition(80, LANES[i]);
//                window.draw(ll);
//            }
//
//            // Player turret
//            sf::RectangleShape turretBase(sf::Vector2f(30, 20));
//            turretBase.setFillColor(sf::Color(80, 80, 180));
//            turretBase.setOrigin(15, 10);
//            turretBase.setPosition(50, LANES[selectedLane]);
//            window.draw(turretBase);
//            sf::RectangleShape barrel(sf::Vector2f(30, 8));
//            barrel.setFillColor(sf::Color(120, 120, 200));
//            barrel.setOrigin(0, 4);
//            barrel.setPosition(50, LANES[selectedLane]);
//            window.draw(barrel);
//
//            // GAME OVER overlay
//            if (state == GAMEOVER) {
//                sf::RectangleShape ov(sf::Vector2f(WIN_W, WIN_H));
//                ov.setFillColor(sf::Color(0, 0, 0, 180));
//                window.draw(ov);
//                if (fontLoaded) {
//                    sf::Text go("GAME OVER", font, 60);
//                    go.setFillColor(sf::Color::Red);
//                    go.setOutlineColor(sf::Color::Black);
//                    go.setOutlineThickness(3);
//                    go.setPosition(WIN_W / 2.f - go.getLocalBounds().width / 2.f, 180);
//                    window.draw(go);
//
//                    std::ostringstream fs;
//                    fs << "Final Score: " << score << "   Wave: " << wave;
//                    sf::Text fsc(fs.str(), font, 28);
//                    fsc.setFillColor(sf::Color::Yellow);
//                    fsc.setPosition(WIN_W / 2.f - fsc.getLocalBounds().width / 2.f, 280);
//                    window.draw(fsc);
//
//                    sf::Text re("Press any key to return to menu", font, 22);
//                    re.setFillColor(sf::Color::White);
//                    re.setPosition(WIN_W / 2.f - re.getLocalBounds().width / 2.f, 360);
//                    window.draw(re);
//                }
//            }
//        }
//
//        // Crosshair follows mouse
//        if (state == PLAYING) drawCrosshair(window, mouse);
//
//        window.display();
//    }
//    return 0;
//}