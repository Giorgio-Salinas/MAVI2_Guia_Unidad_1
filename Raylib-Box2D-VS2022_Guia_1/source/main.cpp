#ifndef NDEBUG
#include <vld.h>
#endif

#include "raylib.h"
#include <box2d.h>
#include <vector>

struct PhysicsBox
{
	b2Body* body;
	float width;
	float height;
	Color color;
};



int main(void)
{
	const int screenWidth = 1000;
	const int screenHeight = 600;

	InitWindow(screenWidth, screenHeight, "MAVI II - Bienvenida: Giorgio Salinas");
	SetTargetFPS(60);

	Color fondo = { 0, 0, 0, 0 };
	Color textoPrincipal = RAYWHITE;
	Color textoSecundario = DARKPURPLE;
	Color sueloColor = Fade(DARKGREEN, 0.7f);

	// Mundo físico
	b2Vec2 gravity(0.0f, 9.8f);
	b2World world(gravity);

	// -----------------------------
	// Suelo estático
	// -----------------------------
	b2BodyDef groundDef;
	groundDef.type = b2_staticBody;
	groundDef.position.Set(screenWidth / 2.0f, screenHeight - 40.0f);
	b2Body* groundBody = world.CreateBody(&groundDef);

	b2PolygonShape groundShape;
	groundShape.SetAsBox(screenWidth / 2.0f, 20.0f);
	groundBody->CreateFixture(&groundShape, 0.0f);

	std::vector<PhysicsBox> boxes;

	float anguloBox = 0.0f;	


	while (!WindowShouldClose()){

		if (IsKeyPressed(KEY_LEFT)) {
			anguloBox -= 0.5f;
		}
		if(IsKeyPressed(KEY_RIGHT)) {
			anguloBox += 0.5f;
		}

		// Avanzar simulación
		world.Step(1.0f / 60.0f, 8, 3);

		if (IsKeyPressed(KEY_SPACE)) {
			
		// Crear cajas dinámicas
	

			b2BodyDef boxDef;
			boxDef.type = b2_dynamicBody;
			float xPos = GetRandomValue(50, 900);
			boxDef.position.Set(xPos, 100.0f);
			boxDef.angle = anguloBox; // Ángulo inicial de la caja

			b2Body* boxBody = world.CreateBody(&boxDef);

			b2PolygonShape boxShape;
			boxShape.SetAsBox(25.0f, 25.0f);

			b2FixtureDef boxFixture;
			boxFixture.shape = &boxShape;
			boxFixture.density = 1.0f;
			boxFixture.friction = 0.4f;
			boxFixture.restitution = 0.5f;

			boxBody->CreateFixture(&boxFixture);


			boxes.push_back({ boxBody, 70.0f, 50.0f, Fade(SKYBLUE, 255.0f) });


		}

		BeginDrawing();
		ClearBackground(fondo);

		// Suelo visual
		DrawRectangle(0, screenHeight - 60, screenWidth, 40, sueloColor);
		DrawRectangleLinesEx({ 0, screenHeight - 60, screenWidth, 40 }, 2, RED);

		//Pre visualizacion del angulo de las cajas
		// Dibuja un rectangulo que no tiene fisica, solo para ver el ángulo
		Rectangle Rect = { 500, 100, 70, 50 }; // En la misma posicion de salida
		Vector2 Origin = { 35, 25 };           // Centro

		DrawRectanglePro(Rect, Origin, anguloBox * RAD2DEG, Fade(GRAY, 0.5f));
		DrawText("Mavix: Ajusta el angulo antes de soltar", 400, 60, 10, GRAY);
		



		// Dibujar cajas

		for (const auto& box : boxes) {
			
			b2Vec2 pos = box.body->GetPosition();
			float angle = box.body->GetAngle() * RAD2DEG;

			Rectangle rect = { pos.x, pos.y, box.width, box.height };

			Vector2 origin = { box.width / 2.0f, box.height / 2.0f };
			DrawRectanglePro(rect, origin, angle, box.color);
			/*DrawRectangleLinesEx(rect, 2, RED); Entendi que el borde rojo
			solo es un dibujo de raylib y no tiene que ver con el hitbox de box2d, 
			por eso lo deje comentado para no confundir
			*/

		}






	

		// Pie
		DrawText("Que belleza Box2D", 300, 540, 20, RAYWHITE);

		EndDrawing();
	}

	CloseWindow();
	return 0;
}