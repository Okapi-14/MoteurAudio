# Audit d'intégration Vulkan / FMOD / ImGui / GLFW

## 1) Conflits actuels

- Le binaire principal (`src/main.cpp` + `Core`) est en pipeline **OpenGL + ImGui OpenGL3**.
- Le renderer Vulkan existe (`VulkanRenderer`) mais n'est pas branché dans le binaire principal.
- Le CMake principal n'ajoute pas encore les dépendances Vulkan ImGui (backend Vulkan) pour l'exécutable principal.

## 2) Ordre d'initialisation recommandé (Vulkan + ImGui)

1. `VkInstance`
2. Surface GLFW (`VkSurfaceKHR`)
3. `VkPhysicalDevice`
4. `VkDevice` + queues
5. Swapchain + image views
6. `VkRenderPass` **ou** Dynamic Rendering (pipeline compatible)
7. `ImGui::CreateContext()`
8. `ImGui_ImplGlfw_InitForVulkan(...)`
9. `ImGui_ImplVulkan_Init(...)` (requiert notamment `VkDescriptorPool`)
10. Upload de la font texture ImGui (command buffer one-shot)

## 3) Dépendances manquantes à prévoir

### Fichiers/sources

- `external/imgui/imgui_impl_vulkan.cpp` (backend ImGui Vulkan)
- code de swapchain (nouveau fichier à créer)
- code d'un descriptor pool pour ImGui (nouveau fichier à créer)

### Bibliothèques CMake

- `vulkan-1.lib` (MSVC) ou `Vulkan::Vulkan`
- conserver `glfw3.lib`
- si migration complète vers Vulkan, retirer ensuite le backend `imgui_impl_opengl3.cpp` et `opengl32.lib`

## 4) Vérifications de robustesse

- Toujours vérifier la validité des handles (`VkInstance`, `VkDevice`) avant usage.
- Vérifier que le descriptor pool ImGui est créé avant `ImGui_ImplVulkan_Init`.
- Détruire ImGui Vulkan backend avant destruction du `VkDevice`.

## 5) État du projet

- Aucun `VkRenderPass` dédié n'est encore présent.
- Aucun descriptor pool ImGui Vulkan n'est encore présent.
- Aucun module swapchain final n'est encore présent.

Ce document sert de plan de réconciliation entre le Core actuel (audio/input/UI) et le pipeline Vulkan en cours d'intégration.
