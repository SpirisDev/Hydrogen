"""Hydrogen - a native Windows GUI framework.

Import as::

    import hydrogen_gui as hg

    app = hg.App()
    window = hg.Window("My Application", 800, 600)
    button = hg.Button("Click Me")
    button.on_click(lambda: hg.MessageBox.show("Hydrogen", "Hello!"))
    window.add(button)
    app.run(window)
"""

from ._hydrogen_gui import (
    App,
    Window,
    Widget,
    Button,
    Label,
    TextInput,
    TextInputMode,
    SizePolicy,
    Checkbox,
    ComboBox,
    ProgressBar,
    Slider,
    TabWidget,
    Layout,
    VerticalLayout,
    HorizontalLayout,
    Menu,
    MenuBar,
    MessageBox,
    FileDialog,
    DirectoryDialog,
    ColorDialog,
    AboutDialog,
    log,
    set_log_level,
    __version__,
)

__all__ = [
    "App",
    "Window",
    "Widget",
    "Button",
    "Label",
    "TextInput",
    "TextInputMode",
    "SizePolicy",
    "Checkbox",
    "ComboBox",
    "ProgressBar",
    "Slider",
    "TabWidget",
    "Layout",
    "VerticalLayout",
    "HorizontalLayout",
    "Menu",
    "MenuBar",
    "MessageBox",
    "FileDialog",
    "DirectoryDialog",
    "ColorDialog",
    "AboutDialog",
    "log",
    "set_log_level",
    "__version__",
]

__version__ = __version__
