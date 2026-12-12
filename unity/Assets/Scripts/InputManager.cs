using UnityEngine;

public class InputManager : MonoBehaviour
{
    [SerializeField] private Pause _pause;
    private PlayerActions _playerActions;

    private void Awake()
    {
        _playerActions = new PlayerActions();
    }

    private void Start()
    {
        _playerActions.Normal.Esc.performed += ctx => _pause.SetActive(true);
    }

    private void OnEnable()
    {
        _playerActions.Normal.Enable();
    }

    private void OnDisable()
    {
        _playerActions.Disable();
    }

    private void OnDestroy()
    {
        _playerActions.Dispose();
    }
}
