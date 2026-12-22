import { createSignal, For } from "solid-js";
import { mount } from "@pocketjs/framework/solid";
import { Text, View } from "@pocketjs/framework/solid/components";
import { connectOverlay } from "@pocketjs/framework/overlay-host";

type State = { title: string };
type Command = { type: "press"; id: string; count: number };

function App() {
  const [count, setCount] = createSignal(0);
  const [title, setTitle] = createSignal("waiting for TJS");
  const overlay = connectOverlay<State, Command>((s) => setTitle(s.title));
  const items = ["Start", "Load", "Config", "Quit"];
  return (
    <View class="w-full h-full flex-col items-center justify-center gap-3 bg-slate-900">
      <Text class="text-xl text-white font-bold">PocketJS on Kirikiri Z</Text>
      <Text class="text-base text-slate-300">{title()}</Text>
      <For each={items}>
        {(label) => (
          <View
            class="w-[240] px-4 py-2 rounded-xl bg-blue-600 focus:bg-orange-500 transition duration-150"
            focusable
            onPress={() => { setCount(count() + 1); overlay.send({ type: "press", id: label, count: count() }); }}
          >
            <Text class="text-base text-white font-bold">{label}</Text>
          </View>
        )}
      </For>
      <Text class="text-sm text-emerald-400">pressed: {count()}</Text>
    </View>
  );
}

mount(() => <App />);
