#include "Renderer/CentralManagerUI.h"
#include "Renderer/FrameBuffer.h"
#include "Renderer/ConsoleRenderer.h"
#include "File Manager/Loader.h"
#include "Input/ParseInput.h"

int main(){
    Loader lda;
    DataLoader data = lda.loadedData("ParameterData");
    ///std::cout << "\nmax: " << data.max << " min: " << data.min;
    CharacterPull pull = CharacterPull(data.max, data.min);
    ParseInput in;
    FrameBuilder frame = FrameBuilder();
    CentralManagerUI ui;
    ConsoleRenderer render;
	CHAR_INFO* buffer = frame.getBuffer();
    ui.EmplaceStringToBuffer(pull.getPulledList(), buffer);
    render.OutputAnotherStuff("Wish simulator", 5, 1);
	render.OutputAnotherStuff("Global counter: " + std::to_string(pull.getCounter()), 2, 3);
	render.OutputAnotherStuff("Least pity five star roll: " + ui.PadString(std::to_string(pull.getLeastPity()), 2), 2, 4);
	render.OutputAnotherStuff("Highest pity five star roll: " + ui.PadString(std::to_string(pull.getHighestPity()), 2), 2, 5);
    render.OutputAnotherStuff("Five star item got: " + ui.PadString(std::to_string(pull.getFiveStarItem()), 5), 2, 6);
    render.OutputFrame(buffer, 2, 9);
    render.OutputAnotherStuff("Press [Space] to roll", 2, 21);
    render.OutputAnotherStuff("Press [Q] to quit", 2, 22);
    ///render.OutputAnotherStuff("max: " + ui.PadString(std::to_string(data.max), 3), 2, 25);
    ///render.OutputAnotherStuff("min: " + ui.PadString(std::to_string(data.min), 3), 2, 26);

    while (true)
    {
        in.GotInput();
        if(in.isPressedByKey(InputKeys::KEY_Q)){
            break;
        }
        if (in.isPressedByKey(InputKeys::KEY_SPACE))
        {
			pull.Pull();
			ui.EmplaceStringToBuffer(pull.getPulledList(), buffer);
            render.OutputAnotherStuff("Global counter: " + std::to_string(pull.getCounter()), 2, 3);
            render.OutputAnotherStuff("Least pity five star roll: " + ui.PadString(std::to_string(pull.getLeastPity()), 2), 2, 4);
	        render.OutputAnotherStuff("Highest pity five star roll: " + ui.PadString(std::to_string(pull.getHighestPity()), 2), 2, 5);
            render.OutputAnotherStuff("Five star item got: " + ui.PadString(std::to_string(pull.getFiveStarItem()), 5), 2, 6);
			render.OutputFrame(buffer, 2, 9);
			in.ResetInput();
        }
    }
    
}
