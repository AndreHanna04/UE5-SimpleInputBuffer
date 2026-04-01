# A simple Blueprint/C++ InputBuffer for UE5
It's compatible with both C++ and Blueprint.
## Installation
Drag the folder into the plugins folder of your project and enable it in the plugin settings

## How To Use
1. Create all input actions and Input Action Mappings as normal
2. Create a C++ or Blueprint Child of the "Action and Function" Class
3. Set the Buffer window and override the "Can Execute" function to check for your custom logic to allow it to execute (this is CanExecute_Implementation in C++)
4. Put the actual Action Logic in the "Execute" Function
5. Set an Input action that this action will activate on
6. Repeat this for all actions you would like to be bufferable
7. Create/Reparent your Controller to the InputBufferController class
8. In the controller blueprint, Add the Input mappings you would like in the "input Mappings" drop down and tick "Init by default" to enable them on begin play
9. In the same blueprint, Add all the ActionAndFunction Classes you made into the "Bufferable Classes" array
10. You're  Finished! You should have buffered actions now.
 
