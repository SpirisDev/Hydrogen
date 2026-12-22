import hydrogen_gui as hg

app = hg.App()

window = hg.Window("Hydrogen Hello", 600, 400)

button = hg.Button("Click Me")

button.on_click(
    lambda: hg.MessageBox.show("Hydrogen", "Hello World!")
)

window.add(button)

app.run(window)
