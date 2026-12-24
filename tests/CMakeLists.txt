# Tests : assertions simples, sans bibliothèque externe.
# Chaque test est un exécutable qui retourne 0 en cas de succès.

foreach(t IN ITEMS test_pendule test_chaine)
  add_executable(${t} ${t}.cpp)
  target_link_libraries(${t} PRIVATE modele)
  add_test(NAME ${t} COMMAND ${t})
endforeach()
