
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <sstream>
#include <ctime>
#include <allegro5/allegro.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_native_dialog.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

using namespace std;

#define ScreenWidth 1000
#define ScreenHeight 800

struct Objeto {

    double x = 0;
    double y = 0;
    int vida = 3;
    int angle = 0;
    int velX = 0;
    int velY = 0;
    int W = 0;
    int H = 0;
    float acel = 0;
};

struct estadisticas {
    int cont_aste_dest = 0;
    int cont_aste_creados = 0;
    int tiempo_juego;
    int balas_disparadas = 0;
    string Nombre;
};

void OutofBounds(Objeto& obj, ALLEGRO_BITMAP* image) {
    obj.H = al_get_bitmap_height(image);
    obj.W = al_get_bitmap_width(image);

    if (obj.x > ScreenWidth + obj.W)
    {
        obj.x = 0;
    }
    if (obj.y > ScreenHeight + obj.H)
    {
        obj.y = 0;
    }
    if (obj.x < 0 - obj.W)
        obj.x = ScreenWidth;
    if (obj.y < 0 - obj.H)
        obj.y = ScreenHeight;
}


bool Collide(Objeto& uno, Objeto& otro) {
    /*long r1 = sqrt(uno.H * uno.H + uno.W * uno.W);
    long r2 = sqrt(otro.H * otro.H + otro.W * otro.W);
    long distx = uno.x - otro.x;
    long disty = uno.y - otro.y;
    long distancia = sqrt(distx * distx + disty * disty);
    if (distancia <= (r1 + r2))
    {
        return true;
    }*/


    if ((otro.x < (uno.x + 100)) && (otro.x > (uno.x - 100)) && (otro.y < (uno.y + 100)) && (otro.y > (uno.y - 100)))
    {
        return true;
    }

    else {
        return false;
    }
}

void creaasteroid(vector<Objeto>& asteroides) {
    Objeto aux = { rand() % ScreenWidth, rand() % ScreenHeight, 2, rand() % 360, 2 * (rand() % 2), 2 * (rand() % 2), 0, 0, 0 };
    asteroides.push_back(aux);
}

void creapartesasteroid(vector<Objeto>& partesasteroides) {
    Objeto aux1 = { rand() % ScreenWidth, rand() % ScreenHeight, 1, rand() % 360, 3 * (rand() % 2), 3 * (rand() % 2), 0, 0, 0 };
    Objeto aux2 = { rand() % ScreenWidth, rand() % ScreenHeight, 1, rand() % 360, 3 * (rand() % 2), 3 * (rand() % 2), 0, 0, 0 };
    partesasteroides.push_back(aux1);
    partesasteroides.push_back(aux2);
}

void destruyeasteroid(vector<Objeto>& asteroides, int& contador) {
    for (auto& a : asteroides) {
        if (a.vida <= 0) {
            a.x = 10000000000000000000;
            contador++;
        }
    }
    if (asteroides.size() > 0) {
        auto i = remove_if(asteroides.begin(), asteroides.end(),
            [&](Objeto o) {return(o.x < 1 || o.y < 1 || o.x >= ScreenWidth || o.y >= ScreenHeight) || o.vida <= 0; });
        if (i != asteroides.end())
            asteroides.erase(i);
    }
}

void pintaasteroid(vector<Objeto>& asteroides, ALLEGRO_BITMAP*& imagen) {
    for (auto& a : asteroides) {
        a.x += a.velX; //Cambia a razón constante
        a.y += a.velY; //Cambia a razón constante
        al_draw_bitmap(imagen, a.x - 2, a.y - 12, NULL);
        OutofBounds(a, imagen);
    }
}

void creabala(vector<Objeto>& balas, Objeto player) {
    Objeto aux = { player.x, player.y, 1, player.angle, 20 * sin(player.angle * 3.14 / 180), -20 * cos(player.angle * 3.14 / 180) };
    balas.push_back(aux);
}


void destruyebala(vector<Objeto>& balas) {
    if (balas.size() > 0) {
        auto i = remove_if(balas.begin(), balas.end(),
            [&](Objeto o) {return(o.x < 1 || o.y < 1 || o.x >= ScreenWidth || o.y >= ScreenHeight) || o.vida <= 0; });
        if (i != balas.end())
            balas.erase(i);
    }
}

void destruyenave(Objeto Nave, bool& para) {
    if (Nave.vida <= 0) {
        //Efectos audiovisuales
        para = true;
    }
}

void pintabala(vector<Objeto>& balas, vector<Objeto>& asteroides, vector<Objeto>& partesasteroides, ALLEGRO_BITMAP*& imagen, int& contador) {
    for (auto& b : balas) {
        b.x += b.velX; //Cambia a razón constante
        b.y += b.velY; //Cambia a razón constante
        al_draw_bitmap(imagen, b.x - 2, b.y - 12, NULL);

        //Colisión bala-asteroide
        for (auto& a : asteroides) {
            if (Collide(a, b)) {
                a.vida -= 1;
                b.vida -= 1;
                destruyeasteroid(asteroides, contador);
                creapartesasteroid(partesasteroides);
            }
            else {
                for (auto& p : partesasteroides) {
                    if (Collide(p, b)) {
                        p.vida -= 1;
                        b.vida -= 1;
                        destruyeasteroid(partesasteroides, contador);
                    }
                }
            }
        }
    }
    destruyebala(balas);
}


void choque(Objeto& Nave, vector<Objeto>& asteroides, vector<Objeto>& partesasteroides, bool& para, int& contador)
{
    for (auto& a : asteroides) {
        if (Collide(a, Nave)) {
            a.vida -= 2;
            Nave.vida -= 1;
            destruyeasteroid(asteroides, contador);
            destruyenave(Nave, para);
        }
        else {
            for (auto& p : partesasteroides) {
                if (Collide(p, Nave)) {
                    p.vida -= 1;
                    Nave.vida -= 1;
                    destruyeasteroid(partesasteroides, contador);
                    destruyenave(Nave, para);
                }
            }
        }
    }
}

void guardararchivo(estadisticas actual) { //Se crea una funcion 
    system("CLS");//limpia la pantalla
    cout << endl << endl; //Se dan 2 saltos de linea
    FILE* archstats; //Se crea un puntero hacia la variable  
    fopen_s(&archstats, "Estadisticas.txt", "w+"); //Se abre un archivo de texto para escribir, en caso 
    //de que no exista se crea uno nuevo, el primer parametro es por referencia

    fprintf_s(archstats, "Nombre del jugador: %s\n", actual.Nombre);
    fprintf_s(archstats, "Asteroides creados: %i   Asteroides destruidos:  %i\n", actual.cont_aste_creados, actual.cont_aste_dest);
    fprintf_s(archstats, "Tiempo total de juego: %i segundos   Balas disparadas:  %i\n", actual.tiempo_juego, actual.balas_disparadas);

    fclose(archstats); //Se cierra el archivo
}

void cargararchivo(estadisticas actual) {//El arreglo no debe ingresar como referencia, pero el contador si para que su valor cambie respecto a lo que se hace en la funcion
    system("CLS");
    FILE* archstats;
    fopen_s(&archstats, "Estadisticas.txt", "r"); //Se abre el archivo en modo de lectura, si no existe no se crea
    if (archstats == NULL) { //No existe el archivo
        cout << "no se encontro el archivo" << endl;
    }
    else { //No se cumple la condicion (El archivo existe)
        while (!feof(archstats)) { //Mientras el archivo no haya terminado
            fscanf_s(archstats, "%s", actual.Nombre);
            fscanf_s(archstats, "%i", actual.cont_aste_creados);
            fscanf_s(archstats, "%i", actual.cont_aste_dest);
            fscanf_s(archstats, "%i", actual.tiempo_juego);
            fscanf_s(archstats, "%i", actual.balas_disparadas);

            printf("Nombre del jugador: %s\n", actual.Nombre);
            printf("Asteroides creados: %i   Asteroides destruidos:  %i\n", actual.cont_aste_creados, actual.cont_aste_dest);
            printf("Tiempo total de juego: %d segundos   Balas disparadas:  %i\n", actual.tiempo_juego, actual.balas_disparadas);
        }
        fclose(archstats);
    }
    cout << endl << " Presione una tecla para continuar..." << endl;
}

int main()
{
    ALLEGRO_DISPLAY* display;

    const float FPS = 60.0;

    int sourceX = 32;
    int sourceY = 0;
    if (!al_init()) {//Si allegro no se ha inicializado
        fprintf(stderr, "No se puede iniciar allegro!\n");
        return -1; //Retorna error
    }
    display = al_create_display(ScreenWidth, ScreenHeight);
    if (!display) {//Si allegro no se ha inicializado
        fprintf(stderr, "No se puede iniciar la pantalla!\n");
        return -1; //Retorna error
    }
    al_set_window_position(display, 200, 200);

    bool done = false;

    int x = 500, y = 300 /*,moveSpeed = 3*/;

    al_install_mouse();
    al_init_image_addon();
    al_install_keyboard();

    al_install_audio();
    al_init_acodec_addon();
    ALLEGRO_SAMPLE* piu = al_load_sample("piu.ogg");
    al_reserve_samples(2);
    ALLEGRO_SAMPLE* song = al_load_sample("intro.ogg");
    ALLEGRO_SAMPLE_INSTANCE* songInstance = al_create_sample_instance(song);
    al_set_sample_instance_playmode(songInstance, ALLEGRO_PLAYMODE_LOOP);
    al_attach_sample_instance_to_mixer(songInstance, al_get_default_mixer());




    ALLEGRO_BITMAP* player = al_load_bitmap("nave.png");
    ALLEGRO_BITMAP* enemyImage = al_load_bitmap("asteroide.png");
    ALLEGRO_BITMAP* menor = al_load_bitmap("menor.png");
    ALLEGRO_BITMAP* Disparo = al_load_bitmap("bala.png");
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / FPS);
    ALLEGRO_TIMER* timbalas = al_create_timer(60.0 / FPS);
    ALLEGRO_TIMER* NewAst = al_create_timer(60.0 / FPS);

    ALLEGRO_EVENT_QUEUE* event_queue = al_create_event_queue();
    al_register_event_source(event_queue, al_get_timer_event_source(timer));
    al_register_event_source(event_queue, al_get_timer_event_source(NewAst));
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_hide_mouse_cursor(display);

    float w = al_get_bitmap_width(player);
    float h = al_get_bitmap_height(player);

    estadisticas Actual;

    al_start_timer(timer);
    al_start_timer(NewAst);
    al_start_timer(timbalas);

    ALLEGRO_KEYBOARD_STATE keyState;
    //ALLEGRO_BITMAP* subBitmap = al_create_sub_bitmap(player, sourceX, sourceY, 64, 200);

    Objeto Nave;
    Nave.angle = 0;
    Nave.W = al_get_bitmap_width(player);
    Nave.H = al_get_bitmap_height(player);
    Nave.x = 500;
    Nave.y = 200;

    vector<Objeto> Vecasteroid;

    vector<Objeto> Vecbala;

    vector<Objeto> Partasteroid;


    al_play_sample_instance(songInstance);


    while (!done) {
        ALLEGRO_EVENT events;
        al_wait_for_event(event_queue, &events);
        al_get_keyboard_state(&keyState);

        double tim = al_get_time();

        if (abs(Nave.angle) > 360) {
            Nave.angle = 0;
        }

        if (events.type == ALLEGRO_EVENT_TIMER) //Crear asteroide cada n segundos
        {
            if (events.timer.source == NewAst) {
                creaasteroid(Vecasteroid);
                Actual.cont_aste_creados++;
            }
        }

        if (events.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
            done = true;
        else if (events.type == ALLEGRO_EVENT_TIMER)
        {
            if (al_key_down(&keyState, ALLEGRO_KEY_UP)) {

                Nave.acel += 0.5;
            }
            else if (al_key_down(&keyState, ALLEGRO_KEY_RIGHT)) {

                Nave.angle += 2;
                al_draw_rotated_bitmap(player, 16, 16, Nave.x, Nave.y, Nave.angle * 3.1415 / 180, NULL);

            }
            else if (al_key_down(&keyState, ALLEGRO_KEY_LEFT)) {

                Nave.angle -= 2;
                al_draw_rotated_bitmap(player, 16, 16, Nave.x, Nave.y, Nave.angle * 3.1415 / 180, NULL);

            }
            else if (al_key_down(&keyState, ALLEGRO_KEY_DOWN)) {

                if (Nave.acel <= 0.5) {
                    Nave.acel = 0;
                }
                else {
                    Nave.acel -= 0.5;
                }
            }
            else if (al_key_down(&keyState, ALLEGRO_KEY_SPACE) || al_key_down(&keyState, ALLEGRO_KEY_ENTER)) {
                if (events.type == ALLEGRO_EVENT_TIMER) //cooldown bala
                {
                    al_play_sample(piu, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, 0);

                    if (int(tim * 100) % 10 == 0) {
                        creabala(Vecbala, Nave);
                        Actual.balas_disparadas++;
                    }
                }
            }
            else if (al_key_down(&keyState, ALLEGRO_KEY_ESCAPE)) {
                done = true;
            }
        }


        /*caso con swithc para modo de juego, movimiento con mouse y clickeo

        if (events.type == ALLEGRO_EVENT_MOUSE_AXES) {

                x = events.mouse.x;

                y = events.mouse.y;
            }
            else if (events.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {

                /*if (events.mouse.button & 1)
                    playerColor = electricBlue;

                else if (events.mouse.button & 2)
                    playerColor = yellow;///encerrado en comentarios/*

        al_draw_rotated_bitmap(player, w / 2, h / 2, x, y, ALLEGRO_PI / 2, 0);
    }





        */
        // enemy.angle += 1;
         //enemy.x += (rand()%(rand()%4))-rand()%4;
         //enemy.y += (rand() % (rand() % 4)) - rand() % 4;
        // enemy.x += -cos(enemy.angle ) ;
        // enemy.y += sin(enemy.angle ) ;


        //ACTUALIZA ASTEROIDE
        /*asteroid.angle = 360 / rand();
        asteroid.velX = rand() % 5;
        asteroid.velY = rand() % 5;

        asteroid.H = al_get_bitmap_height(enemyImage);
        asteroid.W = al_get_bitmap_width(enemyImage);
        OutofBounds(asteroid, enemyImage);

        asteroid.dx = asteroid.velX * sin(asteroid.angle);
        asteroid.dy = asteroid.velY * -cos(asteroid.angle);

        asteroid.x -= asteroid.dx;
        asteroid.y += asteroid.dy;
        */

        //ACTUALIZA NAVE
        Nave.x += sin(Nave.angle * 3.14 / 180) * Nave.acel;
        Nave.y += -cos(Nave.angle * 3.14 / 180) * Nave.acel;

        OutofBounds(Nave, player);

        pintabala(Vecbala, Vecasteroid, Partasteroid, Disparo, Actual.cont_aste_dest);
        pintaasteroid(Vecasteroid, enemyImage);
        pintaasteroid(Partasteroid, menor);
        choque(Nave, Vecasteroid, Partasteroid, done, Actual.cont_aste_dest);
        Actual.tiempo_juego = al_get_time();
        cout << "a" << endl;

        // al_draw_rotated_bitmap(subBitmap, 16, 16, x, y, angle * 3.1415 / 180, NULL);

        al_draw_rotated_bitmap(player, 16, 16, Nave.x, Nave.y, Nave.angle * 3.1415 / 180, NULL);
        //al_draw_rotated_bitmap(enemyImage, 16, 16, asteroid.x, asteroid.y, asteroid.angle * 3.1415 / 180, NULL);
        al_flip_display();
        al_clear_to_color(al_map_rgb(0, 0, 0));
    }
    cout << "Inserte el nombre de jugador: "; cin >> Actual.Nombre;

    cout << Actual.Nombre << system("pause");

    guardararchivo(Actual);
    al_destroy_display(display);
    al_destroy_sample(piu);
    al_destroy_sample(song);
    al_destroy_sample_instance(songInstance);
    al_destroy_timer(timer);
    al_destroy_timer(NewAst);
    al_destroy_timer(timbalas);
    al_destroy_event_queue(event_queue);
    Vecbala.clear();
    Vecasteroid.clear();
    Partasteroid.clear();

    return 0;
}