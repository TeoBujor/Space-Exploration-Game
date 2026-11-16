#pragma once

#include "components/simple_scene.h"
#include "Backend.h"


namespace m1
{
    class Tema1 : public gfxc::SimpleScene
    {
    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

    protected:
        glm::mat3 modelMatrix;

        void Tema1::print_card_and_units(glm::mat3 modelMatrix, Carte carte);

        int mijlocX, mijlocY;
        int x_min_player, x_max_player;
        int y_min_player, y_max_player;
        
        int x_player_hand, y_player_hand,  y_computer_hand;
        int x_first_card_player, x_first_card_computer;

        Backend backend;
        int selected, selected_table;
        int selectedX, selectedY;

        float logic_mouse_x, logic_mouse_y;
        
        int frame = 0;
        

    };
}   // namespace m1
